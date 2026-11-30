#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QAction;
class QStackedWidget;
class QToolBar;
class PatientPage;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(const QString &fullName, QWidget *parent = nullptr);

private:
    QWidget *createWelcomePage();
    void showWelcomePage();
    void showPatientPage();

    QStackedWidget *m_stack = nullptr;
    QToolBar *m_toolBar = nullptr;
    QAction *m_backAction = nullptr;
    QAction *m_patientAction = nullptr;
    PatientPage *m_patientPage = nullptr;
    QString m_fullName;
};

#endif

