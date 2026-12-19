#include "BoardWidget.h"
#include "Game.h"
#include <utility>
#include <QApplication>
#include "MainWindow.h"
#include <QObject>
#include <QShortcut>
#include <QTimer>
#include <QFile>
#include <QMessageBox>
#include <cstdlib>
#include <ctime>
#include <functional>

using Mode = BoardWidget::InputMode;
using Swap = BoardWidget::SwapMode;
static QByteArray levelsPath() {
    return QFile::encodeName(QCoreApplication::applicationDirPath() + "/data/levels.txt");
}

class IntegrationExample : public QObject {
public:
    // 先构造 Game，保证窗口销毁前棋盘一直有效。点击开始时再加载第一关。
    Game g{Level{}};
    QTimer transition;
    static constexpr int delay=1500;
    int remaining=delay;
    MainWindow window{g.getBoard()};
    BoardWidget& w=*window.boardWidget();
    MainWindow::Targets initial{};
    void capture(){
        for(int i=RED;i<=GREEN;i++)initial[i]=g.getTarget(GemType(i));
    }
    bool menu=true, manual = false, resetting = false;
    unsigned generation = 0;

    std::function<bool()> pending;
    explicit IntegrationExample() {
        w.setInputEnabled(false);
        window.showResult(MainWindow::Result::Menu);
        window.show();
        connect(&window,&MainWindow::startRequested,this,[this]{
            clearSession();

            if(!g.loadLevels(levelsPath().constData())){
                QMessageBox::critical(&window,"GemCrush","关卡加载失败");
                return;
            }
            enterLevel();
        });
        connect(&window,&MainWindow::menuRequested,this,[this]{
            clearSession();
            if(g.getPhase()!=WAIT_INPUT) g.restart();
            window.showResult(MainWindow::Result::Menu);
            window.setWindowTitle("GemCrush");
        });
        connect(&window,&MainWindow::restartRequested,this,&IntegrationExample::restart);
        connect(&window,&MainWindow::resumeRequested,this,&IntegrationExample::pause);
        connect(&window,&MainWindow::pauseRequested,this,&IntegrationExample::pause);
        auto key=[&](int code, auto fn){
            auto k=new QShortcut(QKeySequence(code),&window);
            k->setAutoRepeat(false);
            connect(k,&QShortcut::activated,this,fn);
        };
        key(Qt::Key_P,[this]{pause();});
        key(Qt::Key_R,[this]{restart();});
        transition.setSingleShot(true);
        transition.setTimerType(Qt::PreciseTimer);
        connect(&transition,&QTimer::timeout,this,[this]{
            if(!settled() || frozen() || g.getStatus()!=WIN || g.isAllClear()) return;
            if(g.nextLevel()){ ++generation; capture(); refresh(); }
        });
        key(Qt::Key_Escape,[this]{window.close();});
        connect(&w,&BoardWidget::swapRequested,this,[this](Position a,Position b){
            if (!ready() || w.inputMode()!=Mode::Normal) return;
            w.setInputEnabled(false);
            const auto x=g.getGem(a),y=g.getGem(b);
            const auto mode=g.moveGem(a,b)?Swap::Forward:Swap::RoundTrip;
            play([=]{return w.playSwap(a,b,x,y,mode);});
        });
        connect(&w,&BoardWidget::bombClicked,this,[this](Position p){
            if (!ready() || !g.clickBomb(p)) return;
            w.setInputEnabled(false);
            advance();
        });
        connect(&w,&BoardWidget::swapAnimationFinished,this,[this]{
            if (g.getPhase()==SWAPPING) {
                g.nextStep();
                // 真实交换已完成，此时才允许控件交还终帧。
                w.releaseSwapFrame();
            }
            advance();
        });
        connect(&w,&BoardWidget::eliminationAnimationFinished,this,&IntegrationExample::advance);
        connect(&w,&BoardWidget::gravityAnimationFinished,this,&IntegrationExample::advance);
        connect(&w,&BoardWidget::animationsPausedChanged,this,[this](bool paused){
            if (menu || resetting) return;
            if (!paused && !w.animationBusy()) advance();
            else refresh();
        });
        refresh();
    }

    Mode allowed() const {
        if (g.getPhase()!=WAIT_INPUT) return Mode::Disabled;
        if (g.getStatus()==BOMB_ONLY) return Mode::BombOnly;
        if (g.getStatus()==PLAYING && g.getStep()>0) return Mode::Normal;
        return Mode::Disabled;
    }
    bool ready() const {
        return !menu && !resetting && !pending && !w.animationsPaused() && !w.animationBusy()
            && allowed()!=Mode::Disabled;
    }
    void refresh() {
        if(menu) return;
        if (!w.animationBusy() && !pending && g.getPhase()==WAIT_INPUT)
            w.setInputMode(allowed());
        w.setInputEnabled(ready());
        window.refreshInfo(g,initial);
        using Result=MainWindow::Result;
        Result result=Result::None;
        if(settled()){
            if(g.getStatus()==WIN) result=g.isAllClear()?Result::AllClear:Result::Passed;
            if(g.getStatus()==LOSE) result=Result::Failed;
        }
        window.showResult(manual?Result::Paused:result);
        // 手动暂停或窗口隐藏时保留切关倒计时。
        if(result!=Result::Passed){
            transition.stop();
            remaining=delay;
        }else if(frozen()){
            if(transition.isActive()){
                remaining=qMax(1,transition.remainingTime());
                transition.stop();
            }
        }else if(!transition.isActive()) transition.start(remaining);
        QString state=g.isAllClear()?"全部通关":g.getStatus()==WIN?"关卡通过！":
           g.getStatus()==LOSE?"失败 · R 重试":g.getStatus()==BOMB_ONLY?"仅可点击炸弹":"";
        if(manual)state="已暂停 · P 继续";
        window.setWindowTitle(state.isEmpty()?"GemCrush":"GemCrush  |  "+state);
        w.update();
    }
    void pause() {
        if(menu || (settled() && (g.isAllClear() || g.getStatus()==LOSE))) return;
        manual=!manual;
        if (manual) w.pauseAnimations(); else w.resumeAnimations();
        refresh();
    }
    void clearSession() {
        menu=true;
        transition.stop();
        remaining=delay;
        resetting=true;
        // 使上一局已排队的恢复回调失效。
        ++generation;
        pending={};
        w.setInputEnabled(false);
        w.cancelAllAnimations();

        manual=false;
        w.resumeAnimations();
        resetting=false;
    }
    void restart(){
        if(menu || g.isAllClear()) return;
        clearSession();
        g.restart();
        enterLevel();
    }
    void enterLevel(){
        resetting=true;
        window.showResult(MainWindow::Result::None);
        capture();
        menu=false;
        resetting=false;
        refresh();
    }
    bool settled() const {
        return !menu && !resetting && !pending && !w.animationBusy() && g.getPhase()==WAIT_INPUT;
    }
    bool frozen() const {
        return w.animationsPaused() || !window.isVisible() || window.isMinimized();
    }

    // 暂停时按值保留快照和播放请求，恢复后只取用一次。
    void play(std::function<bool()> request) {
        if (w.animationsPaused()) pending=std::move(request);
        else if (!request()) {

            // 启动失败不会收到完成信号。下一轮事件只接续当前局，避免重做已完成的阶段。
            const unsigned turn=generation;
            QTimer::singleShot(0,this,[this,turn]{if(turn==generation)advance();});
        }
        refresh();
    }
    void advance() {
        if (resetting || w.animationsPaused() || w.animationBusy()) return;
        if (pending) {
            auto retry=std::move(pending);
            pending={};
            play(std::move(retry));
            return;
        }
        // 只有 Forward 未启动时才在此补做交换，正常完成已在信号槽中处理。
        if (g.getPhase()==SWAPPING) g.nextStep();
        if (g.getPhase()==MATCHING) g.nextStep();
        if (g.getPhase()==CHECKING) g.nextStep();
        if (g.getPhase()==ELIMINATING) {
            // 普通消除、炸弹生成和引爆共用同一对阶段快照。
            Board before=g.getBoard();
            g.nextStep();
            Board after=g.getBoard();
            play([this,before,after]{return w.playElimination(before,after);});
        } else if (g.getPhase()==FALLING) {
            // 连续推进下落和补充，中间快照只用于计算轨迹。
            Board old=g.getBoard();
            g.nextStep();
            Board dropped=g.getBoard();
            g.nextStep();
            Board filled=g.getBoard();
            play([this,old,dropped,filled]{return w.playGravity(old,dropped,filled);});
        } else refresh();
    }
};

int main(int argc,char**argv) {
    QApplication app(argc,argv);
    std::srand(unsigned(std::time(nullptr)));
    IntegrationExample example;

    return app.exec();
}
