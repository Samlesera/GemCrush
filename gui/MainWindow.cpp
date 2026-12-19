#include "MainWindow.h"
#include "BoardWidget.h"
#include "Game.h"
#include "GemRenderer.h"
#include "Theme.h"
#include <QAbstractButton>
#include <QPainter>
#include <QPaintEvent>
#include <QPainterPath>
#include <QRandomGenerator>

namespace {
using namespace Theme::Window;

QLinearGradient vertical(const QRectF& box, QColor top, QColor bottom)
{
    QLinearGradient g(box.topLeft(), box.bottomLeft());
    g.setColorAt(0, top);
    g.setColorAt(1, bottom);
    return g;
}

void glow(QPainter& p, QPointF c, double r, QColor color)
{
    QRadialGradient light(c, r);
    light.setColorAt(0, color);
    color.setAlpha(0);
    light.setColorAt(1, color);
    p.fillRect(QRectF(c.x()-r,c.y()-r,2*r,2*r), light);
}

void star(QPainter& p, QPointF center, double r, QColor color)
{
    p.save();
    p.translate(center);
    p.scale(r,r);
    p.setPen(Qt::NoPen);
    p.setBrush(color);
    p.drawPolygon(QPolygonF{{0,-1},{.16,-.18},{.8,0},{.16,.18},
                            {0,1},{-.16,.18},{-.8,0},{-.16,-.18}});
    p.restore();
}

void backdrop(QPainter& p, const QRectF& area)
{
    QLinearGradient skyLight(area.topLeft(), area.bottomRight());
    skyLight.setColorAt(0, sky);
    skyLight.setColorAt(.53, middle);
    skyLight.setColorAt(1, violet);
    p.fillRect(area, skyLight);
    const double h = area.height();
    glow(p, {area.width()*.24,0}, h*.72, aurora);
    glow(p, {0,h*.84}, h*.56, nebula);
    glow(p, {area.width(),h*.65}, h*.64, nebula);

    // A local fixed seed keeps the sky static and independent of game randomness.
    QRandomGenerator rng(518);
    p.setPen(Qt::NoPen);
    for (int i=0; i<stars; ++i) {
        QPointF c(rng.generateDouble()*area.width(),rng.generateDouble()*h);
        QColor color = ice;
        color.setAlpha(48+rng.bounded(124));
        const double r = .5+rng.generateDouble();
        p.setBrush(color);
        if (i%7) p.drawEllipse(c,r,r);
        else star(p,c,r*4,color);
    }
    for (int sign : {1,-1}) {
        p.save();
        p.translate(sign==1 ? 0 : area.width(), h);
        p.scale(sign*h,h);
        for (int i=0; i<4; ++i) {
            p.save();
            p.translate(.045*i,.05);
            p.rotate(15*i-17);
            p.scale(1,.95-.14*i);
            p.setPen(QPen(QColor(138,211,255,66),.0014));
            p.setBrush(QColor(112,181,255,26));
            p.drawPolygon(QPolygonF{{-.043,0},{-.043,-.23},{0,-.34},{.043,-.23},{.043,0}});
            p.drawPolygon(QPolygonF{{-.043,-.23},{0,-.34},{.012,-.20}});
            p.drawLine(QPointF(.012,-.20),QPointF(.043,-.23));
            p.drawLine(QPointF(.012,-.20),QPointF(.012,0));
            p.restore();
        }
        p.restore();
    }
}

// Fit the ink bounds rather than the font ascent, including italic overhang.
void lettering(QPainter& p, const QRectF& box, const QString& text, int size,
               QColor color, QColor bottom = {}, bool logo = false)
{
    QFont font(logo ? "Segoe UI Black" : "Microsoft YaHei UI");
    font.setPixelSize(size);
    font.setWeight(logo ? QFont::Black : QFont::Bold);
    font.setItalic(logo);
    QPainterPath path;
    path.addText(0,0,font,text);
    const auto bounds=path.boundingRect();
    if (bounds.isEmpty()) return;
    const auto scale=qMin(1.,qMin(box.width()/bounds.width(),box.height()/bounds.height()));
    p.save();
    p.translate(box.center());
    p.scale(scale,scale);
    p.translate(-bounds.center());
    if (bottom.isValid()) {
        auto gradient=vertical(bounds,color,bottom);
        gradient.setColorAt(.42, color.lighter(115));
        p.strokePath(path.translated(0,logo?4:2),QPen(shade,logo?6:3));
        if (logo) {
            p.strokePath(path.translated(0,2),QPen(blue,3));
            p.strokePath(path,QPen(frost,1.2));
        }
        p.fillPath(path,gradient);
    } else p.fillPath(path,color);
    p.restore();
}

void divider(QPainter& p,double y)
{
    QLinearGradient line(14,0,panelWidth-14,0);
    line.setColorAt(0,Qt::transparent);
    line.setColorAt(.5,bevel);
    line.setColorAt(1,Qt::transparent);
    p.fillRect(QRectF(14,y,panelWidth-28,1),line);
    star(p,{panelWidth/2.,y},6,gold);
}

class CrystalButton final : public QAbstractButton {
public:
    explicit CrystalButton(QWidget* parent):QAbstractButton(parent) {
        setCursor(Qt::PointingHandCursor);
        setText("暂停");
        setAttribute(Qt::WA_Hover);
    }
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.scale(width()/double(panelWidth),height()/double(buttonHeight));
        const QRectF box(2,isDown()?6:2,panelWidth-4,buttonHeight-10);
        p.setPen(Qt::NoPen);
        p.setBrush(shade);
        p.drawRoundedRect(box.translated(0,5),16,16);
        p.setPen(QPen(underMouse()?frost:ice,1.5));
        p.setBrush(vertical(box,isDown()?Theme::Window::pressed:underMouse()?hover:button,metal));
        p.drawRoundedRect(box,16,16);
        p.setPen(QPen(Theme::sheen,1));
        p.setBrush(Qt::NoBrush);
        p.drawRoundedRect(box.adjusted(4,4,-4,-4),12,12);
        p.setPen(Qt::NoPen);
        p.setBrush(frost);
        if (text()!="暂停") {
            lettering(p,box.adjusted(12,4,-12,-4),text(),24,frost);
            return;
        }
        for (int x : {91,101})
            p.drawRoundedRect(QRectF(x,box.center().y()-10,6,20),2,2);
        lettering(p,QRectF(118,box.center().y()-18,64,36),"暂停",23,frost);
    }
};
}

class ResultOverlay final : public QWidget
{
public:
    using Result = MainWindow::Result;
    Result result = Result::None;
    int score = 0;
    std::array<CrystalButton*,3> actions;

    explicit ResultOverlay(MainWindow* host): QWidget(host)
    {
        for(int i=0;i<3;++i){
            actions[i]=new CrystalButton(this);
            connect(actions[i],&QAbstractButton::clicked,this,[this,host,i]{
                switch(result){
                case Result::Menu:
                    if(i==0) emit host->startRequested();
                    else if(i==1) host->showResult(Result::Help);
                    else host->close();
                    break;
                case Result::Help: host->showResult(Result::Menu); break;
                case Result::Paused:
                    if(i==0) emit host->resumeRequested();
                    else if(i==1) emit host->restartRequested();
                    else emit host->menuRequested();
                    break;
                case Result::Failed:
                case Result::AllClear:
                    if(i) emit host->menuRequested();
                    else if(result==Result::Failed) emit host->restartRequested();
                    else emit host->startRequested();
                    break;
                default: break;
                }
            });
        }
    }

    void configure(Result page)
    {
        result=page;
        QStringList labels;
        switch(page){
        case Result::Menu: labels={"开始游戏","游戏说明","退出游戏"}; break;
        case Result::Help: labels={"返回"}; break;
        case Result::Paused: labels={"继续游戏","重新开始","返回主菜单"}; break;
        case Result::Failed: labels={"重新挑战","返回主菜单"}; break;
        case Result::AllClear: labels={"重新游玩","返回主菜单"}; break;
        default: break;
        }
        for(int i=0;i<3;++i){
            actions[i]->setText(labels.value(i));
            actions[i]->setVisible(i<labels.size());
        }
        placeButtons();
        setVisible(page!=Result::None);
        update();
    }

    double scaleFactor() const {
        return qMin(width()/double(design.width()),height()/double(design.height()));
    }
    void placeButtons(){
        const double s=scaleFactor();
        const int top=result==Result::Help?244:result==Result::Paused?-66:
                      result==Result::Menu?0:8;
        for(int i=0;i<3;++i)
            actions[i]->setGeometry(QRectF((width()-panelWidth*s)/2,height()/2.+(top+i*82)*s,
                                           panelWidth*s,buttonHeight*s).toRect());
    }
    void resizeEvent(QResizeEvent*) override { placeButtons(); }

    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        if(result!=Result::Menu && result!=Result::Help)
            p.fillRect(rect(),QColor(4,10,34,184));
        p.translate(width()*.5,height()*.5);
        p.scale(scaleFactor(),scaleFactor());
        if(result==Result::Passed){
            lettering(p,{-275,-48,550,96},"关卡通过！",72,gold,honey);
            return;
        }
        if(result==Result::Menu){
            lettering(p,{-410,-259,820,132},"GemCrush",134,frost,blue,true);
            for(int i=0;i<4;++i)
                drawGem(p,{-162.+i*86,-112,66,66},GemType(RED+i));
            for(int sign:{-1,1}) star(p,{sign*213.,-79},9,gold);
            return;
        }
        const bool help=result==Result::Help;
        const QRectF box=help?QRectF(-370,-338,740,676):QRectF(-229,-213,458,426);
        p.setPen(QPen(vertical(box,ice,rim),2));
        p.setBrush(vertical(box,panelTop,panelBottom));
        p.drawRoundedRect(box,26,26);
        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(rim,1));
        p.drawRoundedRect(box.adjusted(7,7,-7,-7),21,21);
        if(help){
            lettering(p,{-200,-304,400,54},"游戏说明",42,gold,honey);
            const QStringList tips={
                "依次点击相邻宝石，或朝相邻宝石拖动来交换。",
                "横向或纵向连成三颗同色宝石即可消除。",
                "四连及以上会清除整行或整列。",
                "特殊形状的匹配可生成炸弹。",
                "点击炸弹清除周围宝石，还可引发连锁爆炸。",
                "步数用尽后，仍可点击棋盘上剩余的炸弹。",
                "完成本关所有指定颜色的收集目标即可通关。"};
            const GemType icons[]={BLUE,RED,YELLOW,GREEN,BOMB,BOMB,BLUE};
            QFont font("Microsoft YaHei UI");
            font.setPixelSize(22);
            p.setFont(font);
            p.setPen(frost);
            for(int i=0;i<tips.size();++i){
                int y=-222+i*65;
                drawGem(p,QRectF(-315,y,46,46),icons[i]);
                p.drawText(QRect(-248,y,585,46),Qt::AlignLeft|Qt::AlignVCenter,tips[i]);
            }
            return;
        }
        const bool paused=result==Result::Paused;
        lettering(p,{-204,-166,408,64},paused?"游戏暂停":result==Result::Failed?"挑战失败":"全部通关！",50,gold,honey);
        if(!paused) lettering(p,{-200,-83,400,51},QString("本关得分  %1").arg(score),29,frost);
    }
};

MainWindow::MainWindow(const Board& board,QWidget* parent)
    : QWidget(parent), board_(new BoardWidget(board,this)), pause_(new CrystalButton(this)),
      result_(new ResultOverlay(this))
{
    setWindowTitle("GemCrush");
    setMinimumSize(minimum);
    resize(design);
    board_->setAutoFillBackground(false);
    result_->hide();
    connect(pause_,&QAbstractButton::clicked,this,&MainWindow::pauseRequested);
}

void MainWindow::showResult(Result result)
{
    if(result_->result==result) return;
    const bool menu=result==Result::Menu || result==Result::Help;
    board_->setVisible(!menu);
    pause_->setVisible(!menu);
    pause_->setEnabled(result==Result::None || result==Result::Passed);
    result_->setGeometry(result==Result::Passed?board_->geometry():rect());
    result_->configure(result);
    update();
}
void MainWindow::refreshInfo(const Game& game,const Targets& initial)
{
    initial_=initial;
    level_=game.getLevelId();
    moves_=game.getStep();
    score_=game.getScore();
    result_->score=score_;
    for (int i=RED;i<=GREEN;++i)
        remaining_[i]=game.getTarget(GemType(i));
    update(panel_.toAlignedRect());
}

void MainWindow::resizeEvent(QResizeEvent*)
{
    const double scale=qMin(width()/double(design.width()),height()/double(design.height()));
    const double x=(width()-scale*design.width())/2;
    const double y=(height()-scale*design.height())/2;
    const int side=qRound(design.height()*scale);
    board_->setGeometry(qRound(x),qRound(y),side,side);
    result_->setGeometry(result_->result==Result::Passed?board_->geometry():rect());
    panel_={x+(design.width()-panelLeft-panelWidth)*scale,y,panelWidth*scale,design.height()*scale};
    pause_->setGeometry(QRectF(panel_.left(),y+buttonTop*scale,panel_.width(),buttonHeight*scale).toRect());
}

void MainWindow::paintEvent(QPaintEvent* event)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const auto ratio = devicePixelRatioF();
    if (sky_.size() != size()*ratio || sky_.devicePixelRatioF() != ratio) {
        sky_ = QPixmap(size()*ratio);
        sky_.setDevicePixelRatio(ratio);
        sky_.fill(Theme::Window::sky);
        QPainter skyPainter(&sky_);
        skyPainter.setRenderHint(QPainter::Antialiasing);
        backdrop(skyPainter,rect());
    }
    p.drawPixmap(0,0,sky_);
    if(result_->result==Result::Menu || result_->result==Result::Help) return;
    if (!event->rect().intersects(panel_.toAlignedRect())) return;
    p.translate(panel_.topLeft());
    const double scale=panel_.width()/panelWidth;
    p.scale(scale,scale);
    const double cx=panelWidth/2.;
    const QRectF panel(1,129,panelWidth-2,499);
    p.setPen(Qt::NoPen);
    p.setBrush(shade);
    p.drawRoundedRect(panel.translated(0,7),24,24);
    p.setPen(QPen(vertical(panel,ice,rim),1.5));
    p.setBrush(vertical(panel,panelTop,panelBottom));
    p.drawRoundedRect(panel,24,24);
    p.setPen(QPen(rim,1));
    p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(panel.adjusted(6,6,-6,-6),18,18);
    lettering(p,{5,40,panelWidth-10,60},"GemCrush",titleSize,frost,blue,true);
    star(p,{42,45},10,frost);
    star(p,{253,90},6,ice);
    lettering(p,{40,149,panelWidth-80,35},QString("第 %1 关").arg(level_),25,frost);
    for (int s:{-1,1}) {
        star(p,{cx+s*74,167},7,gold);
        p.setPen(QPen(bevel,1));
        p.drawLine(QPointF(cx+s*84,167),QPointF(cx+s*105,167));
    }
    divider(p,201);
    glow(p,{cx,288},104,Theme::Window::aurora);
    lettering(p,{20,216,panelWidth-40,32},"剩余步数",labelSize,ice);
    lettering(p,{18,254,panelWidth-36,80},QString::number(moves_),movesSize,gold,honey);
    divider(p,352);
    lettering(p,{20,366,panelWidth-40,32},"关卡目标",labelSize,ice);
    int count=0;
    for(int i=RED;i<=GREEN;++i) if(initial_[i]>0) ++count;
    int index=0;
    for(int i=RED;i<=GREEN;++i) {
        if(initial_[i]<=0) continue;
        const bool compact=count==4;
        const double stride=compact?112:qMin(100.,228./count);
        const double x=compact?cx+(index%2-.5)*stride:cx+(index-(count-1)*.5)*stride;
        const double y=compact?430+index/2*50:436;
        const double size=compact?42:60;
        const QPointF icon(x-(compact?24:0),y);
        const QPointF value(x+(compact?21:0),y+(compact?0:50));
        drawGem(p,QRectF(icon.x()-size/2,icon.y()-size/2,size,size),GemType(i));
        if (remaining_[i]>0)
            lettering(p,QRectF(value.x()-29,value.y()-17,58,34),QString::number(remaining_[i]),compact?24:28,frost);
        else {
            p.setPen(QPen(done,5,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));
            p.drawPolyline(QPolygonF{value+QPointF(-10,0),value+QPointF(-3,7),value+QPointF(11,-8)});
        }
        ++index;
    }
    divider(p,519);
    lettering(p,{20,533,panelWidth-40,28},"当前得分",labelSize,ice);
    lettering(p,{20,568,panelWidth-40,42},QString::number(score_),scoreSize,frost,ice);
}
