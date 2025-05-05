/*********************************************************************
An Arduino library for interfacing with the Plantower PMS7003 laser
particle counter. This should also work the the PMS5003 sensor,
as they share the same protocol.

For more information about the PMS7003, see README.md.

Written by Jason Striegel.
BSD license. See license.txt for details.
**********************************************************************/

#include "PMS7003.h"

PMS7003::PMS7003()
{
    dataReady = false;
    initialized = false;
    debug = false;
}


void PMS7003::init()
{
    Serial1.begin(9600);
    init(&Serial1);  
}

void PMS7003::init(Stream *s)
{
    dataReady = false;
    serial = s;
    nextByte = 0;
    lastByte = 0;
    bufferIndex = 0;
    initialized = true;
}


// Standby mode. For low power consumption and prolong the life of the sensor.
void PMS7003::sleep()
    {
        uint8_t command[] = { 0x42, 0x4D, 0xE4, 0x00, 0x00, 0x01, 0x73 };
        serial->write(command, sizeof(command));
    }

// Operating mode. Stable data should be got at least 30 seconds after the sensor wakeup from the sleep mode because of the fan's performance.
void PMS7003::wakeUp()
    {
        uint8_t command[] = { 0x42, 0x4D, 0xE4, 0x00, 0x01, 0x01, 0x74 };
        serial->write(command, sizeof(command));
    }

// Active mode. Default mode after power up. In this mode sensor would send serial data to the host automatically.
void PMS7003::activeMode()
    {
        uint8_t command[] = { 0x42, 0x4D, 0xE1, 0x00, 0x01, 0x01, 0x71 };
        serial->write(command, sizeof(command));
        _mode = MODE_ACTIVE;
    }

// Passive mode. In this mode sensor would send serial data to the host only for request.
void PMS7003::passiveMode()
    {
        uint8_t command[] = { 0x42, 0x4D, 0xE1, 0x00, 0x00, 0x01, 0x70 };
        serial->write(command, sizeof(command));
        _mode = MODE_PASSIVE;
    }

// Request read in Passive Mode.
void PMS7003::requestPassiveRead()
    {
        if (_mode == MODE_PASSIVE)
            {
                uint8_t command[] = { 0x42, 0x4D, 0xE2, 0x00, 0x00, 0x01, 0x71 };
                serial->write(command, sizeof(command));
            }
    }

void PMS7003::updateFrame()
    {
        if (!initialized)
            {
                Serial.println("Error: must call PMS7003::init()");
                return;
            }
        dataReady = false;
        if (serial->available())
            {
                nextByte = serial->read();

                if (nextByte == 0x4d && lastByte == 0x42 )
                    {
                        sensorData.bytes[0] = 0x42;
                        bufferIndex=1;
                    }
                sensorData.bytes[bufferIndex] = nextByte;    
                bufferIndex++;
                lastByte = nextByte;
            }
    
        if (bufferIndex == PMS7003_DATA_SIZE)
            {
                if (sensorData.bytes[0] == 0x42 && sensorData.bytes[1] == 0x4d)
                    {
                        if (debug)
                            {
                                dumpBytes();
                            }
                        convertSensorData();
                        if (debug)
                            {
                                dumpBytes();
                            }
                    
                        if(isValidChecksum())
                            {
                                dataReady = true;
                                if (debug)
                                    {
                                        Serial.println("...Checksum is Good");
                                    }
                            }
                        else
                            {
                                if (debug)
                                    {
                                        Serial.println("...Invalid data checksum");
                                    }
                            }
                    }
                else
                    {
                        if (debug)
                            {
                                Serial.println("...Malformed first byte");
                            }
                    }
                bufferIndex=0;
            }   

    }

bool PMS7003::getMode(void)
    {
        return _mode;
    }

bool PMS7003::hasNewData()
    {
    return dataReady;
    }

bool PMS7003::resetDataReady()
    {
        dataReady = false;
        return dataReady;
    }

uint16_t PMS7003::getPM_1_0()
    {
    return sensorData.values.pm_1_0;
    }

uint16_t PMS7003::getPM_2_5()
    {
    return sensorData.values.pm_2_5;
    }

uint16_t PMS7003::getPM_10_0()
    {
    return sensorData.values.pm_10_0;
    }

uint16_t PMS7003::getPM_1_0_atmos()
    {
    return sensorData.values.pm_1_0_atmos;
    }

uint16_t PMS7003::getPM_2_5_atmos()
    {
    return sensorData.values.pm_2_5_atmos;
    }

uint16_t PMS7003::getPM_10_0_atmos()
    {
    return sensorData.values.pm_10_0_atmos;
    }

uint16_t PMS7003::getRawGreaterThan_0_3()
    {
    return sensorData.values.raw_gt_0_3;
    }

uint16_t PMS7003::getRawGreaterThan_0_5()
    {
    return sensorData.values.raw_gt_0_5;
    }

uint16_t PMS7003::getRawGreaterThan_1_0()
    {
    return sensorData.values.raw_gt_1_0;
    }

uint16_t PMS7003::getRawGreaterThan_2_5()
    {
    return sensorData.values.raw_gt_2_5;
    }

uint16_t PMS7003::getRawGreaterThan_5_0()
    {
    return sensorData.values.raw_gt_5_0;
    }

uint16_t PMS7003::getRawGreaterThan_10_0()
    {
    return sensorData.values.raw_gt_10_0;
    }

uint8_t PMS7003::getHWVersion()
    {
    return sensorData.values.version_number;
    }

uint8_t PMS7003::getErrorCode()
    {
    return sensorData.values.error_code;
    }

void PMS7003::dumpBytes()
    {
        for(int i=0; i<PMS7003_DATA_SIZE; i++)
            {
                Serial.print(sensorData.bytes[i], HEX);
                Serial.print(" ");
            }
        Serial.println();
    }

// fix sensor data endianness
void PMS7003::convertSensorData()
    {
        int loc=0;

        // first word (bytes 0 and 1) are 8 bit
        loc += 1;
        
        // next 13 words are 16-bit ints
        for (int i=0; i<13; i++)
            {
                sensorData.words[loc] = uint16FromBufferData(sensorData.bytes, loc*2);
                loc++;
            }
        
        // next word is 2 8-bit bytes
        loc += 1;
        
        // final checksum word is 16-bit
        sensorData.words[loc] = uint16FromBufferData(sensorData.bytes, loc*2);
    }

bool PMS7003::isValidChecksum()
    {
        uint16_t sum = 0;
        
        for(int i=0; i<(PMS7003_DATA_SIZE-2); i++)
            {
                sum += sensorData.bytes[i];
            }
        if(sum == sensorData.values.checksum)
            {
                return 1;
            }
        return 0;
    }

uint16_t PMS7003::uint16FromBufferData(unsigned char *buff, int loc)
    {
        if (loc > PMS7003_DATA_SIZE-2 || loc < 2)
            {
                return -1;
            }
        return ((buff[loc]<<8) + buff[loc+1]);
    }
