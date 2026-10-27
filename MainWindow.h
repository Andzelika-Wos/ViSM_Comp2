#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>

QT_FORWARD_DECLARE_CLASS(QTabWidget)
QT_FORWARD_DECLARE_CLASS(QPlainTextEdit)

//Forward declaration
class VulkanWindow;
class QMenu;
class QMenuBar;
class QAction;
class QDialogButtonBox;

//The class that holds the whole GUI of the application
class MainWindow : public QWidget
{
    Q_OBJECT

public:
    explicit MainWindow(VulkanWindow *vw, QPlainTextEdit *logWidget);


private:
    VulkanWindow *mVulkanWindow{ nullptr };
    QTabWidget *mInfoTab{ nullptr };
    QPlainTextEdit *mLogWidget{ nullptr };

    QMenuBar* createMenu();

    QMenuBar* menuBar{ nullptr };
    QMenu* fileMenu{ nullptr };
    QAction* openFileAction{ nullptr };
    QAction* exitAction{ nullptr };
    std::string mSelectedName;

private slots:
    void openFile();
    void selectName();
};

#endif // MAINWINDOW_H

