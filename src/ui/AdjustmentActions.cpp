#include "MainWindow.h"
#include "AdjustmentNames.h"
#include "AdjustmentDialog.h"
#include "SubjectPanel.h"
#include "effects/Adjustments.h"
#include "imaging/SubjectDialog.h"
#include <QApplication>
#include <QMenuBar>
#include <QDir>
#include <QFileInfo>
#include <QMessageBox>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRandomGenerator>
#include <cmath>

namespace compositor {
namespace {
constexpr int lensPreviewEdge=256;

// Retain the last rendered canvas while a new adjustment or viewport is being
// calculated. Expose events from moving the tool window reuse that canvas.
std::function<void()> installLensViewportPreview(
    EditorProject& project, const ui::EditPanelHost& host)
{
    auto* canvas=project.canvas;
    struct RequestedView {
        NativeCanvas::ViewportBounds bounds;
        std::optional<Document> document;
    };
    auto requested=std::make_shared<RequestedView>();
    auto* job=new ui::ViewportCompositeJob([canvas,&project,requested,view=host.view,valid=host.valid,error=host.error](ui::ViewportCompositeJob::Result result){
        if(!valid())return;
        const auto preview=view();
        const auto* document=preview?preview.get():(project.document?&*project.document:nullptr);
        if(canvas->viewportBounds()!=requested->bounds||!document||result.document!=*document)return;
        if(!result.error.isEmpty()){error(result.error);return;}
        canvas->presentComposite(std::move(result.view),false);
    },canvas);
    canvas->deferViewportComposite=[canvas,owner=&project,requested,view=host.view,valid=host.valid,job]{
        if(!valid())return false;
        const auto bounds=canvas->viewportBounds();
        if(!bounds.valid)return true;
        const auto preview=view();
        const auto* document=preview?preview.get():(owner->document?&*owner->document:nullptr);
        if(!document||(requested->bounds==bounds&&requested->document==*document))return true;
        requested->bounds=bounds;
        requested->document=*document;
        ui::ViewportCompositeJob::Request request;
        request.owner=owner;
        request.document=*document;
        request.x=bounds.x;request.y=bounds.y;
        request.width=bounds.width;request.height=bounds.height;request.units=bounds.units;
        request.lensPreviewMaxEdge=lensPreviewEdge;
        job->invalidate();
        job->submit(std::move(request));
        return true;
    };
    return [canvas,job]{
        canvas->deferViewportComposite={};
        job->invalidate();
        job->deleteLater();
    };
}
}
void MainWindow::setupAdjustmentActions(){
    auto*menu=menuBar()->addMenu("&调整");
    auto*live=menu->addMenu("新建调整图层");
    for(const QString kind:{"Hue/Saturation","Levels","Curves","Exposure","Gradient Map","Grain","Invert","Black & White","Color Balance","Gaussian Blur","Motion Blur","Add Noise","Progressive Blur","Bloom / Glow","RGB Split"}){
        const QString label=ui::adjustmentDisplayName(kind);
        action(menu,label+"…",{},[this,kind]{adjust(kind,false);});
        action(live,label+"…",{},[this,kind]{adjust(kind,true);});
    }
    action(live,"暗角…",{},[this]{adjust("Vignette",true);});
    action(live,"色调对比度…",{},[this]{adjust("Tonal Contrast",true);});
    action(live,"镜头效果…",{},[this]{adjust("Lens Effects",true);});
    action(live,"锐化…",{},[this]{adjust("Sharpen",true);});
    action(live,"减少杂色…",{},[this]{adjust("Reduce Noise",true);});
    action(menu,"编辑调整图层…",{},[this]{if(active()&&!active()->adjustmentJson.empty())adjust({},true,true);});
    auto*filters=menuBar()->addMenu("&滤镜");
    lastFilterAction_=action(filters,"上次滤镜",{},[this]{repeatLastFilter();});
    connect(filters,&QMenu::aboutToShow,this,[this]{
        auto* project=current();
        if(!project||!project->toolState.lastFilterKind)lastFilterAction_->setText("上次滤镜");
        else lastFilterAction_->setText("上次滤镜："+filterKindDisplayName(*project->toolState.lastFilterKind));
    });
    filters->addSeparator();
    const struct {const char* name;int kind;} filterItems[]{{"高斯模糊",0},{"渐进模糊",11},{"动感模糊",1},{"添加杂色",2},{"镜头校正",3},{"Camera Raw 滤镜",10},{"内容识别填充",4},{"暗角",5},{"泛光",6},{"色调对比度",7},{"抖动",8},{"扫描线",9},{"RGB 分离",12},{"镜头效果",13},{"锐化",14},{"减少杂色",17},{"边缘光",15},{"体积光",16}};
    for(const auto& item:filterItems)action(filters,QString(item.name)+"…",{},[this,kind=item.kind]{runFilter(kind);});
    action(filters,"移除背景…",{},[this]{removeBackground();});
}
void MainWindow::adjust(const QString&kind,bool live,bool existing){
    auto*p=current();auto*l=active();
    if(!p||!p->document||(!live&&(!l||!l->raster||l->group||!l->adjustmentJson.empty())))return;
    if(!live&&l->deep&&l->deep->isHdr()&&(kind=="Bloom / Glow"||kind=="RGB Split"))throw std::runtime_error("请先执行“图层 > 将 HDR 转换为 16 位…”，再应用此空间滤镜");
    if(live&&kind=="Reduce Noise"&&std::any_of(p->document->layers.begin(),p->document->layers.end(),[](const Layer&layer){return layer.deep&&layer.deep->isHdr();}))
        throw std::runtime_error("“减少杂色”调整图层仅支持8位。请先执行“图层 > 将 HDR 转换为 16 位…”");
    if(editPanel_)return;
    if(live&&!existing){
        if(p->document->layers.size()>=10000)return;
        Layer added;added.id=newId();added.name=ui::adjustmentDisplayName(kind).toStdString();added.transform={0,0,double(p->document->width),double(p->document->height)};
        auto settings=QJsonDocument::fromJson(QByteArray::fromStdString(effects::defaultAdjustmentJson(kind.toStdString()))).object();
        if(kind=="Gradient Map"){
            auto color=[](const QColor& value){return QJsonObject{{"red",value.redF()},{"green",value.greenF()},{"blue",value.blueF()}};};
            settings["gradientMapSettings"]=QJsonObject{{"shadows",color(foreground_)},{"highlights",color(background_)},{"reversed",false}};
        }
        if(kind=="Grain")settings["grainSettings"]=QJsonObject{{"amount",25},{"size",1.5},{"roughness",50},{"seed",double(QRandomGenerator::global()->generate())}};
        if(kind=="Progressive Blur"||kind=="Bloom / Glow"||kind=="RGB Split"){
            QJsonObject layer{{"progressiveFrom",0},{"progressiveTo",20},{"progressiveRadial",false},{"progressiveInverted",false},{"bloomAmount",40},{"bloomRadius",24},{"rgbSplitDistance",10},{"rgbSplitBlur",0},{"rgbSplitAngle",0},{"rgbSplitRadial",false},{"rgbSplitReach",std::max(1.,std::hypot(p->document->width,p->document->height)/2)}};
            if(kind=="Progressive Blur"){layer["progressiveStart"]=QJsonArray{p->document->width/2.,p->document->height*.35};layer["progressiveEnd"]=QJsonArray{p->document->width/2.,double(p->document->height)};}
            if(kind=="RGB Split")layer["rgbSplitCenter"]=QJsonArray{p->document->width/2.,p->document->height/2.};
            settings["filterLayerSettings"]=layer;
        }
        added.adjustmentJson=QJsonDocument(settings).toJson(QJsonDocument::Compact).toStdString();
        if(l)added.parentId=l->group?l->id:l->parentId;
        const auto at=std::find_if(p->document->layers.begin(),p->document->layers.end(),[&](const Layer& value){return value.id==p->active;});
        const auto index=at==p->document->layers.end()?p->document->layers.size():size_t(at-p->document->layers.begin()+1);
        auto selected=std::vector<std::string>{added.id};auto collapsed=p->collapsedGroups;collapsed.erase(added.parentId);
        const auto name="新建"+kind.toStdString()+"调整图层";
        if(kind=="Lens Effects"){p->composite.setLensPreviewMaxEdge(lensPreviewEdge);p->navigatorCache.setLensPreviewMaxEdge(lensPreviewEdge);}
        edit(name.c_str(),[&](Document& document){document.layers.insert(document.layers.begin()+index,added);p->active=added.id;});
        p->selected=std::move(selected);p->collapsedGroups=std::move(collapsed);p->maskSelected=false;existing=true;
    }
    const auto before=*p->document;const auto id=p->active;
    AdjustmentDialogOptions options;
    if(!live){options.initialAdjustmentJson=p->toolState.filterSettings.beginAdjustment(kind,foreground_,background_);options.onApply=[p](const std::string& json){p->toolState.filterSettings.rememberAdjustment(json);};}
    const auto title=live?QJsonDocument::fromJson(QByteArray::fromStdString(active()->adjustmentJson)).object()["kind"].toString():kind;
    auto host=makeEditPanelHost(*p,before,live?"编辑"+title.toStdString()+"调整图层":title.toStdString());
    std::function<void()> stopLensPreview;
    if(live&&title=="Lens Effects"){
        p->composite.setLensPreviewMaxEdge(lensPreviewEdge);
        p->navigatorCache.setLensPreviewMaxEdge(lensPreviewEdge);
        stopLensPreview=installLensViewportPreview(*p,host);
        auto closed=std::move(host.closed);
        host.closed=[owner=p,closed=std::move(closed),stopLensPreview]{
            stopLensPreview();
            owner->composite.setLensPreviewMaxEdge(0);
            owner->navigatorCache.setLensPreviewMaxEdge(0);
            if(closed)closed();
        };
    }
    try{editPanel_=openAdjustmentPanel(this,before,id,kind,live,existing,options,std::move(host));}
    catch(...){if(stopLensPreview)stopLensPreview();if(live){p->composite.setLensPreviewMaxEdge(0);p->navigatorCache.setLensPreviewMaxEdge(0);if(auto snapshot=p->history.cancel()){p->document=std::move(snapshot->document);p->active=std::move(snapshot->activeLayer);}}throw;}
    refresh(false,false);
}
void MainWindow::removeBackground(){
    auto*p=current();auto*l=active();if(editPanel_||!p||!p->document||!l||!l->raster||l->group||!l->adjustmentJson.empty())return;
    const auto before=*p->document;const auto original=*l;
    auto model=QDir(QApplication::applicationDirPath()).filePath("models/birefnet-lite.onnx");
    if(!QFileInfo::exists(model))model=QStringLiteral(COMPOSITOR_SOURCE_ROOT)+"/dependencies/imaging/model/birefnet-lite.onnx";
    imaging::SubjectDialogOptions options;options.initial=p->toolState.filterSettings.background;
    options.onApply=[p](const imaging::MatteSettings& settings){p->toolState.filterSettings.background=settings;};
    auto host=makeEditPanelHost(*p,before,"移除背景");
    editPanel_=openSubjectPanel(this,before,original,std::filesystem::path(model.toStdWString()),options,std::move(host));refresh(false,false);
}
}
