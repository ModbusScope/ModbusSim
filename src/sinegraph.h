#ifndef SINEGRAPH_H
#define SINEGRAPH_H

#include <QObject>
#include <QTimer>
#include "testslavedata.h"

class SineGraph : public QObject
{
    Q_OBJECT
public:
    explicit SineGraph(TestSlaveData *pSlaveData, QObject *parent = nullptr);

    void setPeriod(uint32_t period);
    void setRegister(uint32_t address);

signals:
    void valueUpdate();

private slots:
    void timerTick();

private:

    QTimer _tickTimer;
    int _tickTime{1};
    quint32 _currentTick{0};
    quint32 _periodMs{1000};

    uint32_t _address{10};
    TestSlaveData *_pSlaveData;

};

#endif // SINEGRAPH_H
