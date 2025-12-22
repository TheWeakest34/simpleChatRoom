#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "chatclient.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btSay_clicked();

    void on_btQuit_clicked();

    void on_btLogin_clicked();

    void connectedToServer();
    void messageReceived(const QString &sender,const QString &text);
    void jsonReceived(const QJsonObject &docObj);
    void userJoined(const QString &userName);
    void userLeft(const QString &userName);
    void userListReceived(const QStringList &list);

private:
    Ui::MainWindow *ui;

    ChatClient *m_chatClient;
};
#endif // MAINWINDOW_H
