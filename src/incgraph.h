#ifndef INCGRAPH_H
#define INCGRAPH_H

#include <QObject>
#include <QTimer>
#include "testslavedata.h"

class IncGraph : public QObject
{
    Q_OBJECT
public:
    explicit IncGraph(TestSlaveData *pSlaveData, QObject *parent = nullptr);

    void setRegisters(uint32_t start, uint32_t count);
    void setState(bool bState);

private slots:
    void timerTick();

private:

    bool _bIncEnabled{false};
    QTimer _tickTimer;
    int _periodMs{1000};

    uint32_t _start{0};
    uint32_t _count{0};

    TestSlaveData *_pSlaveData;
};

#endif // INCGRAPH_H
