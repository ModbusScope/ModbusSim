#include "testslavemodbus.h"
#include <QDebug>

TestSlaveModbus::TestSlaveModbus(TestSlaveData* pTestSlaveData, QObject* parent) : QModbusTcpServer(parent), _pTestSlaveData(pTestSlaveData)
{
}

TestSlaveModbus::~TestSlaveModbus()
{
}

bool TestSlaveModbus::connect(QUrl host, int slaveId)
{
    setConnectionParameter(QModbusDevice::NetworkPortParameter, host.port());
    setConnectionParameter(QModbusDevice::NetworkAddressParameter, host.host());
    setServerAddress(slaveId);

    return connectDevice();
}

void TestSlaveModbus::setException(QModbusPdu::ExceptionCode exception)
{
    _exceptionCode = static_cast<int>(exception);
}

bool TestSlaveModbus::readData(QModbusDataUnit* newData) const
{
    if (!verifyValidHoldingRegister(newData))
    {
        return false;
    }

    for (uint idx = 0; idx < static_cast<uint>(newData->valueCount()); idx++)
    {
        const uint regAddress = static_cast<uint>(newData->startAddress()) + idx;

        if (!_pTestSlaveData->registerState(regAddress))
        {
            return false;
        }

        newData->setValue(idx, _pTestSlaveData->registerValue(regAddress));
    }

    return true;
}

bool TestSlaveModbus::setMap(const QModbusDataUnitMap& map)
{
    if (!map.contains(QModbusDataUnit::HoldingRegisters))
    {
        return false;
    }

    QModbusDataUnit holdingReg = map.value(QModbusDataUnit::HoldingRegisters);

    if (!verifyValidHoldingRegister(&holdingReg))
    {
        return false;
    }

    for (uint idx = 0; idx < static_cast<uint>(holdingReg.valueCount()); idx++)
    {
        const uint regAddress = static_cast<uint>(holdingReg.startAddress()) + idx;
        _pTestSlaveData->setRegisterState(regAddress, true);
        _pTestSlaveData->setRegisterValue(regAddress, holdingReg.value(regAddress));
    }

    emit dataWritten(holdingReg.registerType(), holdingReg.startAddress(), static_cast<int>(holdingReg.valueCount()));

    return true;
}

bool TestSlaveModbus::writeData(const QModbusDataUnit& newData)
{
    if (!verifyValidHoldingRegister(&newData))
    {
        return false;
    }

    for (uint idx = 0; idx < static_cast<uint>(newData.valueCount()); idx++)
    {
        const uint regAddress = static_cast<uint>(newData.startAddress()) + idx;
        _pTestSlaveData->setRegisterState(regAddress, true);
        _pTestSlaveData->setRegisterValue(regAddress, newData.value(regAddress));
    }

    emit dataWritten(newData.registerType(), newData.startAddress(), static_cast<int>(newData.valueCount()));

    return true;
}

QModbusResponse TestSlaveModbus::processRequest(const QModbusPdu& request)
{
    QModbusResponse response;
    if (_exceptionCode == cNoException)
    {
        response = QModbusTcpServer::processRequest(request);
    }
    else
    {
        // Same encoding as QModbusExceptionResponse, built as QModbusResponse to avoid slicing
        const auto exceptionFunctionCode =
          static_cast<QModbusPdu::FunctionCode>(request.functionCode() | QModbusPdu::ExceptionByte);
        response = QModbusResponse(exceptionFunctionCode, static_cast<quint8>(_exceptionCode));
    }

    emit requestProcessed();

    return response;
}

bool TestSlaveModbus::verifyValidHoldingRegister(QModbusDataUnit const* dataUnit) const
{
    if (dataUnit->isValid() && dataUnit->registerType() == QModbusDataUnit::HoldingRegisters &&
        ((dataUnit->valueCount() + static_cast<uint>(dataUnit->startAddress())) <= _pTestSlaveData->size()))
    {
        return true;
    }
    else
    {
        return false;
    }
}
