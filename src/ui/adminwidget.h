#ifndef ADMINWIDGET_H
#define ADMINWIDGET_H

#include <QWidget>
#include <QTabWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QDateTimeEdit>
#include <QComboBox>

class AdminWidget : public QWidget
{
    Q_OBJECT

public:
    explicit AdminWidget(QWidget *parent = nullptr);
    ~AdminWidget();

signals:
    void logoutRequested();

private slots:
    void onAddStudentClicked();
    void onDeleteStudentClicked();
    void onImportStudentsClicked();
    void onExportStudentsClicked();
    
    void onAddExamClicked();
    void onDeleteExamClicked();
    void onStartExamClicked();
    void onEndExamClicked();
    
    void onExportWarningsClicked();
    void onClearWarningsClicked();
    
    void onExportDataClicked();
    void onExportExamsClicked();
    void onExportAllWarningsClicked();
    void onLogoutClicked();
    
    void refreshStudentTable();
    void refreshExamTable();
    void refreshWarningTable();

private:
    void setupUI();
    void setupStudentTab();
    void setupExamTab();
    void setupWarningTab();
    void setupDataTab();
    
    QTabWidget *m_tabWidget;
    
    QTableWidget *m_studentTable;
    QLineEdit *m_studentIdEdit;
    QLineEdit *m_studentNameEdit;
    QComboBox *m_studentGenderCombo;
    QLineEdit *m_studentClassEdit;
    
    QTableWidget *m_examTable;
    QLineEdit *m_examNameEdit;
    QLineEdit *m_examSubjectEdit;
    QSpinBox *m_examDurationSpin;
    QSpinBox *m_examRowsSpin;
    QSpinBox *m_examColsSpin;
    QDateTimeEdit *m_examStartTimeEdit;
    
    QTableWidget *m_warningTable;
    QComboBox *m_warningExamCombo;
    
    QPushButton *m_logoutBtn;
};

#endif
