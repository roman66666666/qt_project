#ifndef SEATWIDGET_H
#define SEATWIDGET_H

#include <QWidget>
#include <QGridLayout>
#include <QPushButton>
#include <QLabel>
#include <QVector>
#include "models/exam.h"

class SeatWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SeatWidget(QWidget *parent = nullptr);
    ~SeatWidget();
    
    void setExam(const Exam &exam);
    void setStudentId(const QString &studentId);
    void loadCurrentExam();
    void refreshSeats();

signals:
    void seatSelected(int seatId, const QString &studentId);
    void backRequested();

private slots:
    void onSeatClicked();
    void onBackClicked();
    void onRandomSeatClicked();

private:
    void setupUI();
    void createSeatGrid(int rows, int cols);
    void updateSeatStatus();
    
    QGridLayout *m_seatGrid;
    QVector<QPushButton*> m_seatButtons;
    QLabel *m_examInfoLabel;
    QLabel *m_studentInfoLabel;
    QPushButton *m_backBtn;
    QPushButton *m_randomBtn;
    
    Exam m_currentExam;
    QString m_studentId;
    int m_selectedSeat;
};

#endif
