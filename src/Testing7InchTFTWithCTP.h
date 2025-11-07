//
// File			Testing7InchTFTWithCTP.h
// Header
//
// Details		<#details#>
//
// Project		 Testing7InchTFTWithCTP
// Developed with PlatformIO/Visual Studio Code
//
// Author		freddie
// 				Kingston Co.
//
// Date			5/13/2024 3:33 PM
// Version		<#version#>
//
// Copyright	© freddie, 2024
// Licence    <#license#>
//
// See			ReadMe.txt for references

#include "Arduino.h"

#ifndef Testing7_TFT_h
    #define Testing7_TFT_h

/*******************************************************************************************************************
 * - Only modify this file to include:
 * - Include files
 * - Function definitions (prototypes)
 * - Constants
 * - External variable definitions, in the appropriate section
 *******************************************************************************************************************/

/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
///                     Include application, user and local libraries
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/// These includes are from the Teensyduino program.

#include <SPI.h>        // For all SPI transactions on TFT, SD Card, and Touch Screen.
#include <time.h>       // This is from the Teensy Libraries for time keeping on the Teensy.
#include <Wire.h>       // This is the One Wire or TWI library.
#include <Stream.h>     // Needed for serial streaming stuff.
//#include <Streaming.h>  // Needed for special serial streaming stuff.
#include <math.h>

/*******************************************************************************************************************
* This definition determines whether the Teensy is using the attached GPS Controller Chip to get time, date, and
* GPS Coordinates.
* Comment this line out if not using the External GPS chip connected on a Serial Bus.
*******************************************************************************************************************/
#define USINGGPS 1      // This flag determines whether the Teensy is using the GPS controller.

    #if defined(USINGGPS)
        // Set this to the GPS hardware serial port you wish to use
        #define GPSHWSERIAL Serial7 // 1 = Serial1, 2 = Serial2, 3 = Serial3, 4 = Serial4 ....
    #endif

//#define USINGGPSINTERRUPT


/*******************************************************************************************************************
* This definition determines whether the Teensy is using the attached FLIR Lepton IR sensor to take IR pictures.
* Comment this line out if not using the External FLIR Lepton chip connected on the SPI Bus.
*******************************************************************************************************************/
//#define USINGFLIRLEPTON 1      // This flag determines whether the Teensy is using the FLIR Lepton IR Sensor.

/*******************************************************************************************************************
* This definition determines whether the Teensy is using the attached DS3231 Clock Module.
* Comment this line out if not using the External DS3231 chip connected on the TWI Bus.
*******************************************************************************************************************/
#define DS3231_INSTALLED 1      // This flag determines whether the Teensy is using the BME680 Sensor.
#if defined(DS3231_INSTALLED)
    #include "DS3231RTC.h"      // This is for the DS3231 time keeping IC, it also has an EEPROM onboard.
    #include "AT24CX.h"         // This library is for using the AT24C32 EEProm on the RTC board.
#endif

/*******************************************************************************************************************
* This definition determines whether the Teensy is using the attached BME680 Temperature, Humidity, Pressure Sensor.
* Comment this line out if not using the External BME680 chip connected on the TWI Bus.
*******************************************************************************************************************/
#define BME680_INSTALLED 1      // This flag determines whether the Teensy is using the BME680 Sensor.
#if defined(BME680_INSTALLED)
    #include "Eds_BME680.h"     // Include the BME680 Sensor library.
#endif

/*******************************************************************************************************************
* This definition determines whether the Teensy is using the attached TMP117 Temperature, Humidity Sensor.
* Comment this line out if not using the External TMP117 chip connected on the TWI Bus.
*******************************************************************************************************************/
//#define TMP117_INSTALLED 1      // This flag determines whether the Teensy is using the TMP117 Sensor.

#if defined(TMP117_INSTALLED)
    #include "TMP117.h"         // Include the TMP117 Temp sensor for calibrating the other temp sensors.
#endif

/*******************************************************************************************************************
* This definition determines whether the Teensy is using the attached TSL2561 Light Sensor.
* Comment this line out if not using the External TSL2561 chip connected on the TWI Bus.
*******************************************************************************************************************/
#define TSL2561_INSTALLED 1      // This flag determines whether the Teensy is using the TSL2561 Sensor.
#if defined(TSL2561_INSTALLED)
    #include "Tsl2561.h"        // Include the Library for the TSL2561 Luminosity Sensor.
    #include "Tsl2561Util.h"    // Include the Library Utility for the TSL2561 Luminosity Sensor.
#endif

/*******************************************************************************************************************
* This definition determines whether the Teensy is using the attached INA226 voltage, Current, and Power Sensor.
* Comment this line out if not using the External INA226 chip connected on the TWI Bus.
*******************************************************************************************************************/
#define INA226_INSTALLED 1      // This flag determines whether the Teensy is using the INA226 Sensor.
#if defined(INA226_INSTALLED)
    #include "INA226.h"
#endif

/*******************************************************************************************************************
* This definition determines whether the Teensy is using the attached PMS7003 Air Particle Size Sensor Module.
* Comment this line out if not using the External PMS7003 Particulate Sensor Module connected on the Serial Bus.
*******************************************************************************************************************/
//#define PMS7003_INSTALLED 1      // This flag determines whether the Teensy is using the PMS7003 Sensor.
#if defined(PMS7003_INSTALLED)
    #include "PMS7003.h"
#endif

/*******************************************************************************************************************
* This definition is for the TFTM07 FT5206 Capacitive Touch Screen Controller.
* This type of touch screen controller is only presently installed on the 7" Screen ER-TFTM070.
* Comment this line out if not using the Capacitive Touch Screen Controller on the 7" TFT.
*******************************************************************************************************************/
#define USE_FT5206_TOUCH

#define MAXTOUCHLIMIT     5  // 1...5


/*******************************************************************************************************************
* This definition is for the TFTM08 build-in 4-wire Resistive Touch Screen Controller.
* This type of touch screen controller is only presently installed on the 8" & 9" Screen ER-TFTM080-2 & ER-TFTM090-2.
* Comment this line out if not using the 4-wire REsistive Touch Screen Controller.
*******************************************************************************************************************/
//#define USE_RA8875_TOUCH  // Resistive touch screen

/*******************************************************************************************************************
* This definition is for the TFTM08 build-in 4-wire Resistive Touch Screen Controller.
* This type of touch screen controller is only presently installed on the 8" & 9" Screen ER-TFTM080-2 & ER-TFTM090-2.
* This is the maximum speed my Master Weather Station can go because of cabling issues.
*******************************************************************************************************************/
//const static uint32_t MAXSPISPEED	= 12000000UL;  //don't go higher than 22000000!;


/// These are includes from the project folder in the PlatformIO lib folder.

//#include "FastCRC.h"            // This library calculates various CRC's using Teensy's builtin math functions.

/// These are include from inside the project
//#include "Audio.h"          // This define is for the Audio library used for the Clock Sounds.

#include "EEPROMex.h"       // This library is to expand on EEPROM reading and writing capabilities.
//#include "EEPROM.h"
#include "Version.h"        // This has the most recent build version

#include "Timezone.h"       // This library is for making Time Zone adjustments on UTC Time.

#include "SparkFun_u-blox_GNSS_Arduino_Library.h" //http://librarymanager/All#SparkFun_u-blox_GNSS
#include "RA8876_t3.h"
#include "font_Arial.h"
#include "glcdfont.c"
//#include "memcpy.h"

#include "Watchdog_t4.h"    // Include the Teensy 4.x Watch dog timer Library.


#include "SparkFun_TouchInput_Driver_FT5xx6.h"

#include "sunset.h"

#include "Buttons.h"

//#include "TeensyTimerTool.h"
//using namespace TeensyTimerTool;

#include <FS.h>
#include <LittleFS.h>
//#include <SD.h>
//#include "MTP_Teensy.h"
//#include "play_wav.h"


/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
///                                     End of include libraries.
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/


/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
///                                             Typdefs
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/

//typedef unsigned char mybyte;
//mybyte getChecksum(char* str);


/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
///                                             Enumerations
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/

enum gpsCompletionCodes
{
    NO_FIX                  = 0,
    DEAD_RECKONING_ONLY     = 1,
    TWO_D_FIX               = 2,
    THREE_D_FIX             = 3,
    GNSS_DR_COMBINED        = 4,
    TIME_FIX_ONLY           = 5

};


enum dotColorSelection
{
    DOT_RED     = 0,
    DOT_YELLOW  = 1,
    DOT_GREEN   = 2,
    DOT_NONE    = 3
};


enum numericKeypadButtonTouched
{
    ZERO_BUTTON         = 0,
    ONE_BUTTON          = 1,
    TWO_BUTTON          = 2,
    THREE_BUTTON        = 3,
    FOUR_BUTTON         = 4,
    FIVE_BUTTON         = 5,
    SIX_BUTTON          = 6,
    SEVEN_BUTTON        = 7,
    EIGHT_BUTTON        = 8,
    NINE_BUTTON         = 9,
    CLEAR_BUTTON        = 10,
    ENTER_BUTTON        = 11,
    DECIMALPNT_BUTTON   = 12,
    MINUS_SIGN_BUTTON   = 13,
    NO_BUTTON           = 14
};


/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
///                                             Structs
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/


/*******************************************************************************************************************
 * This struct is for the System Sensor function.
 *******************************************************************************************************************/
struct SensorState
{ //xx bytes
    
    #if defined(BME680_INSTALLED)
        float BME680TemperatureC = 0;           //32 bits (4 bytes).
        float BME680TemperatureF = 0;           //32 bits (4 bytes).
        float BME680Baro_Pressure = 0;          //32 bits (4 bytes).
        float BME680Relative_Humidity = 0;      //32 bits (4 bytes).
        float BME680gasSensor = 0;              // This sensor measures particulate matter in the air.
        float BME680altitude = 0;               // Altitude is calculated from the Baro_Pressure.
        bool  BME680DataValid = false;               // Valid Data Flag for BME680.
    #endif

    #if defined(TMP117_INSTALLED)
        double tmp117TempC;
        double tmp117TempF;
        TMP117_ALERT tmp117AlertType;
        double tmp117OffsetTemp;
        uint16_t tmp117DeviceID;
        uint16_t tmp117DeviceRev;
        bool tmp117DataValid;               // Valid Data Flag for TMP117.
    #endif

    #if defined(TSL2561_INSTALLED)
        uint TSL2561FullSpectrumLuminosity;
        uint TSL2561IRLuminosity;
        float TSL2561OutputInLux;
        uint8_t TSL2561Gain;
        uint8_t TSL2561Exposure;
        bool TSL2561DataValid;              // Valid Data Flag for the TSL2561
    #endif

}   SensorStruct;


/*******************************************************************************************************************
 * This struct is for the System Sensor function.
 *******************************************************************************************************************/
/*
struct SensorState
{ //xx bytes
    
    float BME680TemperatureC;           //32 bits (4 bytes).
    float BME680TemperatureF;           //32 bits (4 bytes).
    float BME680Baro_Pressure;          //32 bits (4 bytes).
    float BME680Relative_Humidity;      //32 bits (4 bytes).
    float BME680gasSensor;              // This sensor measures particulate matter in the air.
    float BME680altitude;               // Altitude is calculated from the Baro_Pressure.
    bool BME680DataValid;               // Valid Data Flag for BME680.

    float mcp9808TempC;
    float mcp9808TempF;
    uint16_t mcp9808ConfigReg;
    uint8_t mcp9808Resolution;
    uint16_t mcp9808ManufID;
    uint8_t mcp9808DeviceID;
    uint8_t mcp9808Revision;
    float mcp9808TempOffset;
    float mcp9808TupperC;
    float mcp9808TupperF;
    uint8_t mcp9808TUpperStatus;
    float mcp9808TlowerC;
    float mcp9808TlowerF;
    uint8_t mcp9808TlowerStatus;
    float mcp9808TCriticalC;
    float mcp9808TCriticalF;
    uint8_t mcp9808TCriticalStatus;
    bool mcp9808DataValid;               // Valid Data Flag for MCP9808.

    double tmp117TempC;
    double tmp117TempF;
    TMP117_ALERT tmp117AlertType;
    double tmp117OffsetTemp;
    uint16_t tmp117DeviceID;
    uint16_t tmp117DeviceRev;
    bool tmp117DataValid;               // Valid Data Flag for TMP117.

    uint TSL2561FullSpectrumLuminosity;
    uint TSL2561IRLuminosity;
    float TSL2561OutputInLux;
    uint8_t TSL2561Gain;
    uint8_t TSL2561Exposure;
    bool TSL2561DataValid;              // Valid Data Flag for the TSL2561

}   SensorStruct;
*/


/*******************************************************************************************************************
 *                           This struct is for ubx GPS data.
 * This struct is 56 bytes total.
 *******************************************************************************************************************/
struct gpsGNSSStruct
{
    uint32_t iTOW;              // GPS time of week of the navigation epoch: ms
    uint16_t year;              // Year (UTC)
    uint8_t month;              // Month, range 1..12 (UTC)
    uint8_t day;                // Day of month, range 1..31 (UTC)
    uint8_t hour;               // Hour of day, range 0..23 (UTC)
    uint8_t min;                // Minute of hour, range 0..59 (UTC)
    uint8_t sec;                // Seconds of minute, range 0..60 (UTC)

    uint8_t validTime;          // 1 = valid UTC time of day
    uint8_t validDate;          // 1 = valid UTC Date

    uint8_t fullyResolved;      // 1 = UTC time of day has been fully resolved (no seconds uncertainty)..

    uint32_t tAcc;              // Time accuracy estimate (UTC): ns
    int32_t nano;               // Fraction of second, range -1e9 .. 1e9 (UTC): ns
 
    uint8_t fixType;            // GNSSfix Type:
                                // 0: no fix
                                // 1: dead reckoning only
                                // 2: 2D-fix
                                // 3: 3D-fix
                                // 4: GNSS + dead reckoning combined
                                // 5: time only fix

    uint8_t numSV;              // Number of satellites used in Nav Solution
    float lon;                  // Longitude: adjusted by dividing by 10 Million.
    float lat;                  // Latitude: adjusted by dividing by 10 Million.
    float hMSL;                 // Height above mean sea level: adjusted by Multipling by 0.00328084.
    float gSpeed;               // Ground Speed (2-D): adjusted to m/sec by multipling by 0.001.
    int32_t headMot;            // Heading of motion (2-D): deg * 1e-5

    int32_t headVeh;            // Heading of vehicle (2-D): deg * 1e-5
    int16_t magDec;             // Magnetic declination: deg * 1e-2
    bool valid = false;         // Data has just been refreshed and is valid.
}   gpsUBXDataStruct;


/*******************************************************************************************************************
*                           This struct is for the TFT touchscreen points touched.
* This struct is 4 bytes total.
*******************************************************************************************************************/
// Touch screen struct.
struct touchedPoints
{
    int16_t xPosition;
    int16_t yPosition;
};

/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
///                                             Constants
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/

///             Debug constants.

#define DEBUG       true             // Turn on/off wait for Serial USB monitor, and verify setup completes.


//#define STATUS_LINE_OUTPUT            // Display status line output on TFT Display at the bottom of the TFT.

//#define DEBUG_COPY_TO_DIFF_SYS_SUB      // Display the Move data file to another file system info for debugging.
//#define DEBUG_MEDIA_TRANSFER_SUB        // Display the media Transfer sub detail info for debugging.

//#define ONE_SECOND_TICKS                                // Display 1 second tic marks (.) on monitor output for debugging.

//#define SDCARD_PRINT_DIRECTORY                          // This define if true will print the current root directory on the SD Card.
//#define FORMAT_SD_CARD_BEFORE_USING                     // Format the SD Card before using it, this is mostly used for testing purposes.
//#define CREATE_SDCARD_FILE_IN_SUBDIRECTORY              // This define if true creates a File in the subdirectory on the SD card.
//#define DEBUG_SD_CARD_STARTUP_CODE                      // Display the detail workings for debugging the SD Card Startup code.

//#define DEBUG_STOPLOGGINGDATATO_DISK_SUB                // Display the stop logging data to disk debugging info on the Serial monitor.
//#define DEBUG_LOGGINGDATA_TO_RAMDISK_SUB                // Display the media Transfer sub detail info for debugging.
//#define DEBUG_COPY_DATA_FROM_SDCARD_TO_QSPI_FLASH       // Display the details of the data file copy from SD Card to the QSPI Flash File System.
//define DEBUG_COPY_DATA_FROM_SDCARD_TO_QSPI_FLASH_DETAILS       // Display the details of the data file copy from SD Card to the QSPI Flash File System.
//#define DEBUG_COPY_RAMDISK_TO_SDCARD_SUB                // Display the detail working for debug of the copy ramdisk to sdcard subroutine.

//#define DEBUG_CREATE_NEW_DATAFILE_AND_STARTLOGGING_SUB  // Display the detail workings for debug of the create New Data File And Start Logging subroutine.

//#define DEBUG_STARTUP_CODE                              // Display the detail workings for debugging the startup Code.
#define DEBUG_STARTUP_CRASHDUMP                             // Display the Crash Report right after startup.
//#define DEBUG_STARTUP_LITTLEFS_CODE                     // Display the detail workings for debugging the startup LittleFS Code.
//#define DEBUG_STARTUP_LITTLEFS_FLASH_CODE               // Display the detail working for debugging the Littls FS Flash File System startup Code.
//#define DEBUG_STARTUP_LITTLEFS_FLASH_INIT
//#define DEBUG_STARTUP_DISPLAY_EEPROM_SETTINGS           // Display the details of the information stored in EEPROM on Serial Monitor.
#define DEBUG_STARTUP_BME680
//#define DEBUG_STARTUP_TSL2561                           // Show the details of the startup of the TSL2561 Luminosity Sensor.
#define DEBUG_STARTUP_INA226                            // Display the detail of the startup of the INA226 Voltage, Current, and Power Sensor.
//#define DEBUG_DISPLAY_INA226_DATA                       // Display the detail of the INA226 Voltage, Current, and Power Sensor display data Sub.
//#define DEBUG_STARTUP_GPSMODULE_DEBUG                   // Show the details of the debug output of the GPS/GNSS built-in debug output.
#define DEBUG_SUB_SET_PREFERENCES                       // Show the details of the sub Set Preferences.
#define DEBUG_SUB_REMOVE_SET_PREFERENCES_OBJECTS        // Show the details of the sub remove set preferences objects.
#define DEBUG_SUB_SET_TIME_PREFERENCES                  // Show the details of the sub set time preferences.
#define DEBUG_SUB_REMOVE_SET_TIME_PREFERENCES_OBJECTS   // Show the details of the sub remove set time  preferences objects.
#define DEBUG_SUB_SET_DAY_OF_WEEK                       // Show the details of the sub set day of the week.
#define DEBUG_SUB_SET_TIME_ZONE                         // Show the details of the sub set time zone.
#define DEBUG_SUB_REMOVE_SET_TIME_ZONE_OBJECTS          // Show the details of the sub remove time zone objects.
#define DEBUG_SUB_SET_SCREEN_PREFERENCES                // Show the details of the sub set screen preferences.
#define DEBUG_SUB_REMOVE_SET_SCREEN_PREFERENCES_OBJECTS // Show the details of the sub remove set screen preferences objects.
#define DEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPAD        // Show the details of the sub get number from numeric keypad.
#define DEBUG_SUB_REMOVE_GET_NUMBER_FROM_NUMERIC_KEYPAD_OBJECTS // Show the details of the sub remove get number from numeric keypad objects.
#define DEBUG_WAIT_FOR_ANOTHER_TOUCH_SUB                // Show the details of the sub wait for another touch.
#define DEBUG_SUB_NUMERIC_KEYPAD                        // Show the details of the sub numeric keypad.
#define DEBUG_SUB_TFT_PRINT_KEYPAD_MESSAGE              // Show the details of the sub TFT print keypad message.
#define DEBUG_SUB_TFT_PRINT_KEYPAD_ANSWER               // Show the details of the sub TFt print keypad answer.
//#define DEBUG_BME680_GET_SENSOR_DATA                    // Show the details of the sub Get Sensor Data from the BME680.

#define PRINT_TIME_ON_TERMINAL              true
//#define DEBUG_PLAY_WAVE_FILES               true
//#define DEBUG_PLAY_WAVE_FILES_ERRORS        true

//#define DEBUG_LOOP_CLOCK_CHIME_SOUNDS                   // Display the details of the clock sounds in the main Loop at 1 second intervals.
//#define DEBUG_LOOP_CLOCK_TICK_TOCK_SOUNDS               // Display the details of the clock sounds in the main Loop at 1 second intervals.
//#define DEBUG_LOOP_CLOCK_BONG_SOUNDS                    // Display the details of the clock sounds in the main Loop at 1 second intervals.
//#define DEBUG_LOOP_TEN_SECOND_COUNT                     // Display the detail workings for degubbing the Loop Ten Second Count code.
//#define DEBUG_LOOP_2_MINUTE_COUNT                       // Display the detail workings for debugging the Loop two minute Count code.
//#define DEBUG_LOOP_MIDNIGHT_TIME                        // Display the detail workings for debugging the Loop Midnight hour code.
//#define DEBUG_LOOP_TFTSTATUS_LINE_INFO                  // Display the detail working for debugging the Loop TFT status line outputs.
#define DEBUG_LOOP_BME680_OUTPUT
//#define DEBUG_LOOP_TEMPSENSORS_CALIBRATION              // Display the Temp Sensors Calibration data debug info in the Main Loop.
//#define DEBUG_LOOP_TSL2561                              // Display the details working for debugging the Main Loop code for the TSL2561.
//#define DEBUG_LOOP_TSL2561_TEST_GAINS                   // Display the various gains & sensitivities of the Luminosity Sensor.
#define LOOP_DEBUG_TOUCH_PANEL                          // Display the touch panel info on the serial monitor.

//#define DEBUG_COMPARETMP117_WITHOTHERS                  // Display the Compare TMP117 temp sensor output with the other temp sensors.
//#define DEBUG_CALIBRATE_BME680_SENSOR                   // Display the Calibrate BME680 using the TMP117 as reference debug info.
//#define DEBUG_CALIBRATE_MCP9808_SENSOR                  // Display the Calibrate MCP9808 using the TMP117 as reference debug info.

//#define DEBUG_DAYOFMONTH_FOR_TESTING                    // Change the naming of the RamDisk file day of the month for testing purposes.

#define DEBUG_GPS_LOOP_MESSAGES                         // Display the details for debugging GPS info in the Main Loop Code.
//#define DEBUG_PRINT_DIRECTORY_SUB                       // Display the detail workings for debugging the Print Directory code.
//#define DEBUG_RESTARTGPS_GPSMODULE_DEBUG                // Show the details of the debug output of the GPS/GNSS built-in debug output.
//#define DEBUG_GPSOUTPUTDATA_GPSMODULE_DEBUG             // Show the details of the debug output of the GPS/GNSS built-in debug output.
//#define DEBUG_GPSOUTPUT_LIMITEDDATAOUTPUT_GPSMODULE     // Display on Serial USB Monitor, limited output from the GPS/GNSS of debug messages.
//#define DEBUG_GPSOUTPUT_FULLDEBUGOUTPUT_GPSMODULE       // Display on the Serial USB monitor, full output from the GPS/GNSS of debug messages.

//#define DEBUG_SENSORREADINGS_TSL2561                    // Debug the Take Sensor Readings Subroutine.

//#define PRINT_PMS7003_INFO_TO_MONITOR                   // Print info from PMS7003 air quality sensor to the Serial monitor (USB Port).

//#define DEBUGSUNRISESUNSETSUB                           // Print details from the sunrise/sunset subroutine to the Serial Moniter.

#define DEBUGIRSENSOR                                   // Print details from the sunrise/sunset subroutine to the Serial Moniter.



/*******************************************************************************************************************
* These definitions are for the RA8875 TFT display.
*******************************************************************************************************************/

/*******************************************************************************************************************
* These variables are for the horizontal pixel size (Xsize), Vertical pixel size (Ysize), LineNumber (0-271), (0-479)
* or (0-1023), and current position of the cursor (Xposition) (0-799) or (0-479).
* The RA8875_FONTSCALE varible is for the multiplier of the standard (8 x 16) font size provided with the TFT lib.
* A multiplier of 0 means the font size will be 8 x 16, a multiplier of 1 means the font size will be 16 x 32 ...
*******************************************************************************************************************/

/// Uncomment one of these display definition:
//#define TFTM043
//#define TFTM07_5
//#define TFTM08
//#define TFTM09
#define TFTM07_6
//#define TFTM101

#if defined(TFTM043)
    #define X_CONST 480  // These setting are for the 4.2" display (ER-TFTM043-3) 480 x 272 pixels.
    #define Y_CONST 272  // These setting are for the 4.2" display (ER-TFTM043-3) 480 x 272 pixels.
    #define RA8875_FONTSCALE  1  // Font size is 1 or 16 wide x 32 high pixels.

    #if (RA8875_FONTSCALE == 0)
        #define Xsize 8
        #define Ysize 16

    #elif (RA8875_FONTSCALE == 1)
        #define Xsize 16
        #define Ysize 32

    #elif (RA8875_FONTSCALE == 2)
        #define Xsize 32
        #define Ysize 64

    #elif (RA8875_FONTSCALE == 3)
        #define Xsize 64
        #define Ysize 128
    #endif  // #if RA8875_FONTSCALE == 0

    #define YnumberOfRows (Y_CONST / Ysize)
    #define XnumberOfColumns (X_CONST / Xsize)
#endif

/*******************************************************************************************************************
* These definitions are for the TFTM07, TFTM08, or TFTM09 in (X = 800, Y = 480) mode which has 50 Columns,
* and 15 rows of text when the display is in the Landscape mode.
*******************************************************************************************************************/

#ifdef TFTM07_5
    #define X_CONST 800  // These setting are for the 7" display (ER-TFTM07-5) 800 x 480 pixels.
    #define Y_CONST 480  // These setting are for the 7" display (ER-TFTM07-5) 800 x 480 pixels.

    #define RA8875_FONTSCALE 1  // Font size is 1 or 16 wide x 32 high pixels.

    #if (RA8875_FONTSCALE == 0)
        #define Xsize 8
        #define Ysize 16

    #elif (RA8875_FONTSCALE == 1)
        #define Xsize 16
        #define Ysize 32

    #elif (RA8875_FONTSCALE == 2)
        #define Xsize 32
        #define Ysize 64

    #elif (RA8875_FONTSCALE == 3)
        #define Xsize 64
        #define Ysize 128
    #endif  // #if RA8875_FONTSCALE == 0

    #define YnumberOfRows (Y_CONST / Ysize)
    #define XnumberOfColumns (X_CONST / Xsize)


/*******************************************************************************************************************
 * These definitions are for 50 Rows of text when the display is in the Landscape mode. (X = 800, Y = 480).
 * Font size is 1 or 16 wide x 32 high pixels.
 *******************************************************************************************************************/
#define XLEFT    0  // Left side of screen.

#define XCOL1 0
#define XCOL2  Xsize
#define XCOL3  (2 * Xsize)
#define XCOL4  (3 * Xsize)
#define XCOL5  (4 * Xsize)
#define XCOL6  (5 * Xsize)
#define XCOL7  (6 * Xsize)
#define XCOL8  (7 * Xsize)
#define XCOL9  (8 * Xsize)
#define XCOL10  (9 * Xsize)
#define XCOL11  (10 * Xsize)
#define XCOL12  (11 * Xsize)
#define XCOL13  (12 * Xsize)
#define XCOL14  (13 * Xsize)
#define XCOL15  (14 * Xsize)
#define XCOL16  (15 * Xsize)
#define XCOL17  (16 * Xsize)
#define XCOL18  (17 * Xsize)
#define XCOL19  (18 * Xsize)
#define XCOL20  (19 * Xsize)
#define XCOL21  (20 * Xsize)
#define XCOL22  (21 * Xsize)
#define XCOL23  (22 * Xsize)
#define XCOL24  (23 * Xsize)

#define XMIDDLE 399  // Middle of the screen horizonal.

#define XCOL25  (24 * Xsize)
#define XCOL26  (25 * Xsize)
#define XCOL27  (26 * Xsize)
#define XCOL28  (27 * Xsize)
#define XCOL29  (28 * Xsize)
#define XCOL30  (29 * Xsize)
#define XCOL31  (30 * Xsize)
#define XCOL32  (31 * Xsize)
#define XCOL33  (32 * Xsize)
#define XCOL34  (33 * Xsize)
#define XCOL35  (34 * Xsize)
#define XCOL36  (35 * Xsize)
#define XCOL37  (36 * Xsize)
#define XCOL38  (37 * Xsize)
#define XCOL39  (38 * Xsize)
#define XCOL40  (39 * Xsize)
#define XCOL41  (40 * Xsize)
#define XCOL42  (41 * Xsize)
#define XCOL43  (42 * Xsize)
#define XCOL44  (43 * Xsize)
#define XCOL45  (44 * Xsize)
#define XCOL46  (45 * Xsize)
#define XCOL47  (46 * Xsize)
#define XCOL48  (47 * Xsize)
#define XCOL49  (48 * Xsize)
#define XCOL50  (49 * Xsize)

#define XRIGHT 799  // Extreme right of screen.

/*******************************************************************************************************************
 * These definitions are for 15 Rows of text when the display is in the Landscape mode. (X = 800, Y = 480).
 * Font size is 1 or 16 wide x 32 high pixels.
 *******************************************************************************************************************/
#define YTOP 0  // Top of screen.

#define YLINE1 0
#define YLINE2  Ysize
#define YLINE3  (2 * Ysize)
#define YLINE4  (3 * Ysize)
#define YLINE5  (4 * Ysize)
#define YLINE6  (5 * Ysize)
#define YLINE7  (6 * Ysize)

#define YMIDDLE 239  // Middle of the screen vertically
#define YLINE8  (7 * Ysize)
#define YLINE9  (8 * Ysize)
#define YLINE10  (9 * Ysize)
#define YLINE11  (10 * Ysize)
#define YLINE12  (11 * Ysize)
#define YLINE13  (12 * Ysize)
#define YLINE14  (13 * Ysize)
#define YLINE15  (14 * Ysize)

#define YBOTTOM 479  // Bottom row of screen.

#endif


#if defined(TFTM08)
    #define X_CONST 800  // These setting are for the 7" display (ER-TFTM08-5) 800 x 480 pixels.
    #define Y_CONST 480  // These setting are for the 7" display (ER-TFTM08-5) 800 x 480 pixels.
    #define RA8875_FONTSCALE    1  // Font size is 1 or 16 wide x 32 high pixels.

    #if (RA8875_FONTSCALE == 0)
        #define Xsize 8
        #define Ysize 16

    #elif (RA8875_FONTSCALE == 1)
        #define Xsize 16
        #define Ysize 32

    #elif (RA8875_FONTSCALE == 2)
        #define Xsize 32
        #define Ysize 64

    #elif (RA8875_FONTSCALE == 3)
        #define Xsize 64
        #define Ysize 128
    #endif  // #if RA8875_FONTSCALE == 0

    #define YnumberOfRows (Y_CONST / Ysize)
    #define XnumberOfColumns (X_CONST / Xsize)


/*******************************************************************************************************************
 * These definitions are for 50 Rows of text when the display is in the Landscape mode. (X = 800, Y = 480).
 * Font size is 1 or 16 wide x 32 high pixels.
 *******************************************************************************************************************/
#define XLEFT    0  // Left side of screen.

#define XCOL1 0
#define XCOL2  Xsize
#define XCOL3  (2 * Xsize)
#define XCOL4  (3 * Xsize)
#define XCOL5  (4 * Xsize)
#define XCOL6  (5 * Xsize)
#define XCOL7  (6 * Xsize)
#define XCOL8  (7 * Xsize)
#define XCOL9  (8 * Xsize)
#define XCOL10  (9 * Xsize)
#define XCOL11  (10 * Xsize)
#define XCOL12  (11 * Xsize)
#define XCOL13  (12 * Xsize)
#define XCOL14  (13 * Xsize)
#define XCOL15  (14 * Xsize)
#define XCOL16  (15 * Xsize)
#define XCOL17  (16 * Xsize)
#define XCOL18  (17 * Xsize)
#define XCOL19  (18 * Xsize)
#define XCOL20  (19 * Xsize)
#define XCOL21  (20 * Xsize)
#define XCOL22  (21 * Xsize)
#define XCOL23  (22 * Xsize)
#define XCOL24  (23 * Xsize)

#define XMIDDLE 399  // Middle of the screen horizonal.

#define XCOL25  (24 * Xsize)
#define XCOL26  (25 * Xsize)
#define XCOL27  (26 * Xsize)
#define XCOL28  (27 * Xsize)
#define XCOL29  (28 * Xsize)
#define XCOL30  (29 * Xsize)
#define XCOL31  (30 * Xsize)
#define XCOL32  (31 * Xsize)
#define XCOL33  (32 * Xsize)
#define XCOL34  (33 * Xsize)
#define XCOL35  (34 * Xsize)
#define XCOL36  (35 * Xsize)
#define XCOL37  (36 * Xsize)
#define XCOL38  (37 * Xsize)
#define XCOL39  (38 * Xsize)
#define XCOL40  (39 * Xsize)
#define XCOL41  (40 * Xsize)
#define XCOL42  (41 * Xsize)
#define XCOL43  (42 * Xsize)
#define XCOL44  (43 * Xsize)
#define XCOL45  (44 * Xsize)
#define XCOL46  (45 * Xsize)
#define XCOL47  (46 * Xsize)
#define XCOL48  (47 * Xsize)
#define XCOL49  (48 * Xsize)
#define XCOL50  (49 * Xsize)

#define XRIGHT 799  // Extreme right of screen.

/*******************************************************************************************************************
 * These definitions are for 15 Rows of text when the display is in the Landscape mode. (X = 800, Y = 480).
 * Font size is 1 or 16 wide x 32 high pixels.
 *******************************************************************************************************************/
#define YTOP 0  // Top of screen.

#define YLINE1 0
#define YLINE2  Ysize
#define YLINE3  (2 * Ysize)
#define YLINE4  (3 * Ysize)
#define YLINE5  (4 * Ysize)
#define YLINE6  (5 * Ysize)
#define YLINE7  (6 * Ysize)

#define YMIDDLE 239  // Middle of the screen vertically
#define YLINE8  (7 * Ysize)
#define YLINE9  (8 * Ysize)
#define YLINE10  (9 * Ysize)
#define YLINE11  (10 * Ysize)
#define YLINE12  (11 * Ysize)
#define YLINE13  (12 * Ysize)
#define YLINE14  (13 * Ysize)
#define YLINE15  (14 * Ysize)

#define YBOTTOM 479  // Bottom row of screen.

#endif


#if defined(TFTM09)
    #define X_CONST 800  // These setting are for the 7" display (ER-TFTM09-5) 800 x 480 pixels.
    #define Y_CONST 480  // These setting are for the 7" display (ER-TFTM09-5) 800 x 480 pixels.
    #define RA8875_FONTSCALE    1  // Font size is 1 or 16 wide x 32 high pixels.

    #if (RA8875_FONTSCALE == 0)
        #define Xsize 8
        #define Ysize 16

    #elif (RA8875_FONTSCALE == 1)
        #define Xsize 16
        #define Ysize 32

    #elif (RA8875_FONTSCALE == 2)
        #define Xsize 32
        #define Ysize 64

    #elif (RA8875_FONTSCALE == 3)
        #define Xsize 64
        #define Ysize 128
        #endif  // #if RA8875_FONTSCALE == 0

    #define YnumberOfRows (Y_CONST / Ysize)
    #define XnumberOfColumns (X_CONST / Xsize)


/*******************************************************************************************************************
 * These definitions are for 50 Rows of text when the display is in the Landscape mode. (X = 800, Y = 480).
 * Font size is 1 or 16 wide x 32 high pixels.
 *******************************************************************************************************************/
#define XLEFT    0  // Left side of screen.

#define XCOL1 0
#define XCOL2  Xsize
#define XCOL3  (2 * Xsize)
#define XCOL4  (3 * Xsize)
#define XCOL5  (4 * Xsize)
#define XCOL6  (5 * Xsize)
#define XCOL7  (6 * Xsize)
#define XCOL8  (7 * Xsize)
#define XCOL9  (8 * Xsize)
#define XCOL10  (9 * Xsize)
#define XCOL11  (10 * Xsize)
#define XCOL12  (11 * Xsize)
#define XCOL13  (12 * Xsize)
#define XCOL14  (13 * Xsize)
#define XCOL15  (14 * Xsize)
#define XCOL16  (15 * Xsize)
#define XCOL17  (16 * Xsize)
#define XCOL18  (17 * Xsize)
#define XCOL19  (18 * Xsize)
#define XCOL20  (19 * Xsize)
#define XCOL21  (20 * Xsize)
#define XCOL22  (21 * Xsize)
#define XCOL23  (22 * Xsize)
#define XCOL24  (23 * Xsize)

#define XMIDDLE 399  // Middle of the screen horizonal.

#define XCOL25  (24 * Xsize)
#define XCOL26  (25 * Xsize)
#define XCOL27  (26 * Xsize)
#define XCOL28  (27 * Xsize)
#define XCOL29  (28 * Xsize)
#define XCOL30  (29 * Xsize)
#define XCOL31  (30 * Xsize)
#define XCOL32  (31 * Xsize)
#define XCOL33  (32 * Xsize)
#define XCOL34  (33 * Xsize)
#define XCOL35  (34 * Xsize)
#define XCOL36  (35 * Xsize)
#define XCOL37  (36 * Xsize)
#define XCOL38  (37 * Xsize)
#define XCOL39  (38 * Xsize)
#define XCOL40  (39 * Xsize)
#define XCOL41  (40 * Xsize)
#define XCOL42  (41 * Xsize)
#define XCOL43  (42 * Xsize)
#define XCOL44  (43 * Xsize)
#define XCOL45  (44 * Xsize)
#define XCOL46  (45 * Xsize)
#define XCOL47  (46 * Xsize)
#define XCOL48  (47 * Xsize)
#define XCOL49  (48 * Xsize)
#define XCOL50  (49 * Xsize)

#define XRIGHT 799  // Extreme right of screen.

/*******************************************************************************************************************
 * These definitions are for 15 Rows of text when the display is in the Landscape mode. (X = 800, Y = 480).
 * Font size is 1 or 16 wide x 32 high pixels.
 *******************************************************************************************************************/
#define YTOP 0  // Top of screen.

#define YLINE1 0
#define YLINE2  Ysize
#define YLINE3  (2 * Ysize)
#define YLINE4  (3 * Ysize)
#define YLINE5  (4 * Ysize)
#define YLINE6  (5 * Ysize)
#define YLINE7  (6 * Ysize)

#define YMIDDLE 239  // Middle of the screen vertically
#define YLINE8  (7 * Ysize)
#define YLINE9  (8 * Ysize)
#define YLINE10  (9 * Ysize)
#define YLINE11  (10 * Ysize)
#define YLINE12  (11 * Ysize)
#define YLINE13  (12 * Ysize)
#define YLINE14  (13 * Ysize)
#define YLINE15  (14 * Ysize)

#define YBOTTOM 479  // Bottom row of screen.

#endif


#if defined(TFTM07_6)
    #define X_CONST 1024  // These setting are for the 10.1" display (ER-TFTM101-5) 1024 x 600 pixels.
    #define Y_CONST 600  // These setting are for the 10.1" display (ER-TFTM101-5) 1024 x 600 pixels.
    #define RA8875_FONTSCALE    1  // Font size is 1 or 16 wide x 32 high pixels.

    #if (RA8875_FONTSCALE == 0)
        #define Xsize 8
        #define Ysize 16

    #elif (RA8875_FONTSCALE == 1)
        #define Xsize 16
        #define Ysize 32

    #elif (RA8875_FONTSCALE == 2)
        #define Xsize 32
        #define Ysize 64

    #elif (RA8875_FONTSCALE == 3)
        #define Xsize 64
        #define Ysize 128
    #endif  // #if RA8875_FONTSCALE == 0

    #define YnumberOfRows (Y_CONST / Ysize)
    #define XnumberOfColumns (X_CONST / Xsize)


    /*******************************************************************************************************************
    * These definitions are for 50 Rows of text when the display is in the Landscape mode. (X = 1024, Y = 600).
    * Font size is 0 or 8 wide x 16 high pixels.
    *******************************************************************************************************************/
    #define XLEFT    0  // Left side of screen.

    #define XCOL1 0
    #define XCOL2  Xsize
    #define XCOL3  (2 * Xsize)
    #define XCOL4  (3 * Xsize)
    #define XCOL5  (4 * Xsize)
    #define XCOL6  (5 * Xsize)
    #define XCOL7  (6 * Xsize)
    #define XCOL8  (7 * Xsize)
    #define XCOL9  (8 * Xsize)
    #define XCOL10  (9 * Xsize)
    #define XCOL11  (10 * Xsize)
    #define XCOL12  (11 * Xsize)
    #define XCOL13  (12 * Xsize)
    #define XCOL14  (13 * Xsize)
    #define XCOL15  (14 * Xsize)
    #define XCOL16  (15 * Xsize)
    #define XCOL17  (16 * Xsize)
    #define XCOL18  (17 * Xsize)
    #define XCOL19  (18 * Xsize)
    #define XCOL20  (19 * Xsize)
    #define XCOL21  (20 * Xsize)
    #define XCOL22  (21 * Xsize)
    #define XCOL23  (22 * Xsize)
    #define XCOL24  (23 * Xsize)

    #define XCOL25  (24 * Xsize)
    #define XCOL26  (25 * Xsize)
    #define XCOL27  (26 * Xsize)
    #define XCOL28  (27 * Xsize)
    #define XCOL29  (28 * Xsize)
    #define XCOL30  (29 * Xsize)
    #define XCOL31  (30 * Xsize)
    #define XCOL32  (31 * Xsize)
    #define XCOL33  (32 * Xsize)
    #define XCOL34  (33 * Xsize)
    #define XCOL35  (34 * Xsize)
    #define XCOL36  (35 * Xsize)
    #define XCOL37  (36 * Xsize)
    #define XCOL38  (37 * Xsize)
    #define XCOL39  (38 * Xsize)
    #define XCOL40  (39 * Xsize)
    #define XCOL41  (40 * Xsize)
    #define XCOL42  (41 * Xsize)
    #define XCOL43  (42 * Xsize)
    #define XCOL44  (43 * Xsize)
    #define XCOL45  (44 * Xsize)
    #define XCOL46  (45 * Xsize)
    #define XCOL47  (46 * Xsize)
    #define XCOL48  (47 * Xsize)
    #define XCOL49  (48 * Xsize)
    #define XCOL50  (49 * Xsize)
    #define XCOL51  (50 * Xsize)
    #define XCOL52  (51 * Xsize)
    #define XCOL53  (52 * Xsize)
    #define XCOL54  (53 * Xsize)
    #define XCOL55  (54 * Xsize)
    #define XCOL56  (55 * Xsize)
    #define XCOL57  (56 * Xsize)
    #define XCOL58  (57 * Xsize)
    #define XCOL59  (58 * Xsize)
    #define XCOL60  (59 * Xsize)
    #define XCOL61  (60 * Xsize)
    #define XCOL62  (61 * Xsize)
    #define XCOL63  (62 * Xsize)
    #define XCOL64  (63 * Xsize)

    #define XMIDDLE 511  // Middle of the screen horizonal.

    #define XCOL65  (64 * Xsize)
    #define XCOL66  (65 * Xsize)
    #define XCOL67  (66 * Xsize)
    #define XCOL68  (67 * Xsize)
    #define XCOL69  (68 * Xsize)
    #define XCOL70  (69 * Xsize)
    #define XCOL71  (70 * Xsize)
    #define XCOL72  (71 * Xsize)
    #define XCOL73  (72 * Xsize)
    #define XCOL74  (73 * Xsize)
    #define XCOL75  (74 * Xsize)
    #define XCOL76  (75 * Xsize)
    #define XCOL77  (76 * Xsize)
    #define XCOL78  (77 * Xsize)
    #define XCOL79  (78 * Xsize)
    #define XCOL80  (79 * Xsize)
    #define XCOL81  (80 * Xsize)
    #define XCOL82  (81 * Xsize)
    #define XCOL83  (82 * Xsize)
    #define XCOL84  (83 * Xsize)
    #define XCOL85  (84 * Xsize)
    #define XCOL86  (85 * Xsize)
    #define XCOL87  (86 * Xsize)
    #define XCOL88  (87 * Xsize)
    #define XCOL89  (88 * Xsize)
    #define XCOL90  (89 * Xsize)
    #define XCOL91  (90 * Xsize)
    #define XCOL92  (91 * Xsize)
    #define XCOL93  (92 * Xsize)
    #define XCOL94  (93 * Xsize)
    #define XCOL95  (94 * Xsize)
    #define XCOL96  (95 * Xsize)
    #define XCOL97  (96 * Xsize)
    #define XCOL98  (97 * Xsize)
    #define XCOL99  (98 * Xsize)
    #define XCOL100  (99 * Xsize)
    #define XCOL101  (100 * Xsize)
    #define XCOL102  (101 * Xsize)
    #define XCOL103  (102 * Xsize)
    #define XCOL104  (103 * Xsize)
    #define XCOL105  (104 * Xsize)
    #define XCOL106  (105 * Xsize)
    #define XCOL107  (106 * Xsize)
    #define XCOL108  (107 * Xsize)
    #define XCOL109  (108 * Xsize)
    #define XCOL110  (109 * Xsize)
    #define XCOL111  (110 * Xsize)
    #define XCOL112  (111 * Xsize)
    #define XCOL113  (112 * Xsize)
    #define XCOL114  (113 * Xsize)
    #define XCOL115  (114 * Xsize)
    #define XCOL116  (115 * Xsize)
    #define XCOL117  (116 * Xsize)
    #define XCOL118  (117 * Xsize)
    #define XCOL119  (118 * Xsize)
    #define XCOL120  (119 * Xsize)
    #define XCOL121  (120 * Xsize)
    #define XCOL122  (121 * Xsize)
    #define XCOL123  (122 * Xsize)
    #define XCOL124  (123 * Xsize)
    #define XCOL125  (124 * Xsize)
    #define XCOL126  (125 * Xsize)
    #define XCOL127  (126 * Xsize)
    #define XCOL128  (127 * Xsize)
    #define XRIGHT 1023  // Extreme right of screen.

    /*******************************************************************************************************************
     * These definitions are for 15 Rows of text when the display is in the Landscape mode. (X = 1024, Y = 600).
     * Font size is 0 or 8 wide x 16 high pixels.
     *******************************************************************************************************************/
    #define YTOP 0  // Top of screen.

    #define YLINE1 0
    #define YLINE2  Ysize
    #define YLINE3  (2 * Ysize)
    #define YLINE4  (3 * Ysize)
    #define YLINE5  (4 * Ysize)
    #define YLINE6  (5 * Ysize)
    #define YLINE7  (6 * Ysize)
    #define YLINE8  (7 * Ysize)
    #define YLINE9  (8 * Ysize)
    #define YLINE10  (9 * Ysize)
    #define YLINE11  (10 * Ysize)
    #define YLINE12  (11 * Ysize)
    #define YLINE13  (12 * Ysize)
    #define YLINE14  (13 * Ysize)
    #define YLINE15  (14 * Ysize)
    #define YLINE16  (15 * Ysize)
    #define YLINE17  (16 * Ysize)
    #define YLINE18  (17 * Ysize)

    #define YMIDDLE 299  // Middle of the screen vertically

    #define YLINE19  (18 * Ysize)
    #define YLINE20  (19 * Ysize)
    #define YLINE21  (20 * Ysize)
    #define YLINE22  (21 * Ysize)
    #define YLINE23  (22 * Ysize)
    #define YLINE24  (23 * Ysize)
    #define YLINE25  (24 * Ysize)
    #define YLINE26  (25 * Ysize)
    #define YLINE27  (26 * Ysize)
    #define YLINE28  (27 * Ysize)
    #define YLINE29  (28 * Ysize)
    #define YLINE30  (29 * Ysize)
    #define YLINE31  (30 * Ysize)
    #define YLINE32  (31 * Ysize)
    #define YLINE33  (32 * Ysize)
    #define YLINE34  (33 * Ysize)
    #define YLINE35  (34 * Ysize)
    #define YLINE36  (35 * Ysize)
    #define YLINE37  (36 * Ysize)

    #define YBOTTOM 599  // Bottom row of screen.

#endif


#if defined(TFTM101)
    #define X_CONST 1024  // These setting are for the 10.1" display (ER-TFTM101-5) 1024 x 600 pixels.
    #define Y_CONST 600  // These setting are for the 10.1" display (ER-TFTM101-5) 1024 x 600 pixels.
    #define RA8875_FONTSCALE    1  // Font size is 1 or 16 wide x 32 high pixels.

    #if (RA8875_FONTSCALE == 0)
        #define Xsize 8
        #define Ysize 16

    #elif (RA8875_FONTSCALE == 1)
        #define Xsize 16
        #define Ysize 32

    #elif (RA8875_FONTSCALE == 2)
        #define Xsize 32
        #define Ysize 64

    #elif (RA8875_FONTSCALE == 3)
        #define Xsize 64
        #define Ysize 128
    #endif  // #if RA8875_FONTSCALE == 0

    #define YnumberOfRows (Y_CONST / Ysize)
    #define XnumberOfColumns (X_CONST / Xsize)


    /*******************************************************************************************************************
    * These definitions are for 50 Rows of text when the display is in the Landscape mode. (X = 1024, Y = 600).
    * Font size is 0 or 8 wide x 16 high pixels.
    *******************************************************************************************************************/
    #define XLEFT    0  // Left side of screen.

    #define XCOL1 0
    #define XCOL2  Xsize
    #define XCOL3  (2 * Xsize)
    #define XCOL4  (3 * Xsize)
    #define XCOL5  (4 * Xsize)
    #define XCOL6  (5 * Xsize)
    #define XCOL7  (6 * Xsize)
    #define XCOL8  (7 * Xsize)
    #define XCOL9  (8 * Xsize)
    #define XCOL10  (9 * Xsize)
    #define XCOL11  (10 * Xsize)
    #define XCOL12  (11 * Xsize)
    #define XCOL13  (12 * Xsize)
    #define XCOL14  (13 * Xsize)
    #define XCOL15  (14 * Xsize)
    #define XCOL16  (15 * Xsize)
    #define XCOL17  (16 * Xsize)
    #define XCOL18  (17 * Xsize)
    #define XCOL19  (18 * Xsize)
    #define XCOL20  (19 * Xsize)
    #define XCOL21  (20 * Xsize)
    #define XCOL22  (21 * Xsize)
    #define XCOL23  (22 * Xsize)
    #define XCOL24  (23 * Xsize)

    #define XCOL25  (24 * Xsize)
    #define XCOL26  (25 * Xsize)
    #define XCOL27  (26 * Xsize)
    #define XCOL28  (27 * Xsize)
    #define XCOL29  (28 * Xsize)
    #define XCOL30  (29 * Xsize)
    #define XCOL31  (30 * Xsize)
    #define XCOL32  (31 * Xsize)
    #define XCOL33  (32 * Xsize)
    #define XCOL34  (33 * Xsize)
    #define XCOL35  (34 * Xsize)
    #define XCOL36  (35 * Xsize)
    #define XCOL37  (36 * Xsize)
    #define XCOL38  (37 * Xsize)
    #define XCOL39  (38 * Xsize)
    #define XCOL40  (39 * Xsize)
    #define XCOL41  (40 * Xsize)
    #define XCOL42  (41 * Xsize)
    #define XCOL43  (42 * Xsize)
    #define XCOL44  (43 * Xsize)
    #define XCOL45  (44 * Xsize)
    #define XCOL46  (45 * Xsize)
    #define XCOL47  (46 * Xsize)
    #define XCOL48  (47 * Xsize)
    #define XCOL49  (48 * Xsize)
    #define XCOL50  (49 * Xsize)
    #define XCOL51  (50 * Xsize)
    #define XCOL52  (51 * Xsize)
    #define XCOL53  (52 * Xsize)
    #define XCOL54  (53 * Xsize)
    #define XCOL55  (54 * Xsize)
    #define XCOL56  (55 * Xsize)
    #define XCOL57  (56 * Xsize)
    #define XCOL58  (57 * Xsize)
    #define XCOL59  (58 * Xsize)
    #define XCOL60  (59 * Xsize)
    #define XCOL61  (60 * Xsize)
    #define XCOL62  (61 * Xsize)
    #define XCOL63  (62 * Xsize)
    #define XCOL64  (63 * Xsize)

    #define XMIDDLE 511  // Middle of the screen horizonal.

    #define XCOL65  (64 * Xsize)
    #define XCOL66  (65 * Xsize)
    #define XCOL67  (66 * Xsize)
    #define XCOL68  (67 * Xsize)
    #define XCOL69  (68 * Xsize)
    #define XCOL70  (69 * Xsize)
    #define XCOL71  (70 * Xsize)
    #define XCOL72  (71 * Xsize)
    #define XCOL73  (72 * Xsize)
    #define XCOL74  (73 * Xsize)
    #define XCOL75  (74 * Xsize)
    #define XCOL76  (75 * Xsize)
    #define XCOL77  (76 * Xsize)
    #define XCOL78  (77 * Xsize)
    #define XCOL79  (78 * Xsize)
    #define XCOL80  (79 * Xsize)
    #define XCOL81  (80 * Xsize)
    #define XCOL82  (81 * Xsize)
    #define XCOL83  (82 * Xsize)
    #define XCOL84  (83 * Xsize)
    #define XCOL85  (84 * Xsize)
    #define XCOL86  (85 * Xsize)
    #define XCOL87  (86 * Xsize)
    #define XCOL88  (87 * Xsize)
    #define XCOL89  (88 * Xsize)
    #define XCOL90  (89 * Xsize)
    #define XCOL91  (90 * Xsize)
    #define XCOL92  (91 * Xsize)
    #define XCOL93  (92 * Xsize)
    #define XCOL94  (93 * Xsize)
    #define XCOL95  (94 * Xsize)
    #define XCOL96  (95 * Xsize)
    #define XCOL97  (96 * Xsize)
    #define XCOL98  (97 * Xsize)
    #define XCOL99  (98 * Xsize)
    #define XCOL100  (99 * Xsize)
    #define XCOL101  (100 * Xsize)
    #define XCOL102  (101 * Xsize)
    #define XCOL103  (102 * Xsize)
    #define XCOL104  (103 * Xsize)
    #define XCOL105  (104 * Xsize)
    #define XCOL106  (105 * Xsize)
    #define XCOL107  (106 * Xsize)
    #define XCOL108  (107 * Xsize)
    #define XCOL109  (108 * Xsize)
    #define XCOL110  (109 * Xsize)
    #define XCOL111  (110 * Xsize)
    #define XCOL112  (111 * Xsize)
    #define XCOL113  (112 * Xsize)
    #define XCOL114  (113 * Xsize)
    #define XCOL115  (114 * Xsize)
    #define XCOL116  (115 * Xsize)
    #define XCOL117  (116 * Xsize)
    #define XCOL118  (117 * Xsize)
    #define XCOL119  (118 * Xsize)
    #define XCOL120  (119 * Xsize)
    #define XCOL121  (120 * Xsize)
    #define XCOL122  (121 * Xsize)
    #define XCOL123  (122 * Xsize)
    #define XCOL124  (123 * Xsize)
    #define XCOL125  (124 * Xsize)
    #define XCOL126  (125 * Xsize)
    #define XCOL127  (126 * Xsize)
    #define XCOL128  (127 * Xsize)
    #define XRIGHT 1023  // Extreme right of screen.

    /*******************************************************************************************************************
     * These definitions are for 15 Rows of text when the display is in the Landscape mode. (X = 1024, Y = 600).
     * Font size is 0 or 8 wide x 16 high pixels.
     *******************************************************************************************************************/
    #define YTOP 0  // Top of screen.

    #define YLINE1 0
    #define YLINE2  Ysize
    #define YLINE3  (2 * Ysize)
    #define YLINE4  (3 * Ysize)
    #define YLINE5  (4 * Ysize)
    #define YLINE6  (5 * Ysize)
    #define YLINE7  (6 * Ysize)
    #define YLINE8  (7 * Ysize)
    #define YLINE9  (8 * Ysize)
    #define YLINE10  (9 * Ysize)
    #define YLINE11  (10 * Ysize)
    #define YLINE12  (11 * Ysize)
    #define YLINE13  (12 * Ysize)
    #define YLINE14  (13 * Ysize)
    #define YLINE15  (14 * Ysize)
    #define YLINE16  (15 * Ysize)
    #define YLINE17  (16 * Ysize)
    #define YLINE18  (17 * Ysize)

    #define YMIDDLE 299  // Middle of the screen vertically

    #define YLINE19  (18 * Ysize)
    #define YLINE20  (19 * Ysize)
    #define YLINE21  (20 * Ysize)
    #define YLINE22  (21 * Ysize)
    #define YLINE23  (22 * Ysize)
    #define YLINE24  (23 * Ysize)
    #define YLINE25  (24 * Ysize)
    #define YLINE26  (25 * Ysize)
    #define YLINE27  (26 * Ysize)
    #define YLINE28  (27 * Ysize)
    #define YLINE29  (28 * Ysize)
    #define YLINE30  (29 * Ysize)
    #define YLINE31  (30 * Ysize)
    #define YLINE32  (31 * Ysize)
    #define YLINE33  (32 * Ysize)
    #define YLINE34  (33 * Ysize)
    #define YLINE35  (34 * Ysize)
    #define YLINE36  (35 * Ysize)
    #define YLINE37  (36 * Ysize)

    #define YBOTTOM 599  // Bottom row of screen.

#endif


/*******************************************************************************************************************
 * These definitions are for the Button Class.
 *******************************************************************************************************************/
////////////////////////////////////////////////////////////////////////////////////////////////////////
/// These next 3 defines are for the 2 button Panel.
/// There are 2 Buttons.
////////////////////////////////////////////////////////////////////////////////////////////////////////
// Set Width, Height, and round rectangle radius of the buttons.
#define TwoButtonPanel_Width ( 20 * Xsize )    // Allow room for 20 characters wide.  // (20 x 16) = 320
#define TwoButtonPanel_Height (6 * Ysize)      //  Allow room for 6 characters high.  // (6 x 32) = 192
#define TwoButtonPanel_radius 10                // The radius of the rounded rectangle.

// Set location for the first button
#define TwoButtonPanel1st_XPosition ( ( XMIDDLE - (X_CONST / 4) ) - ( TwoButtonPanel_Width / 2 ) )  // Starting 1stXPosition = [ [ (512) - [(1024 ÷ 4) = 256] = 256 ] - [ 320 ÷ 2 ] = 160 ] = 96
#define TwoButtonPanel1st_YPosition ( ( YMIDDLE - (Y_CONST / 4) ) - ( TwoButtonPanel_Height / 2 ) )  // Starting 1stYPosition = [ [300 - (600 ÷ 4) = 150 ] - [ (192 ÷ 2) = 96 ] ] = 54

// Set location for the second button
#define TwoButtonPanel2nd_XPosition ( ( XMIDDLE + (X_CONST / 2) ) - ( TwoButtonPanel_Width / 2 ) )  // Starting 1stXPosition = [ [ (512) + [ (1024 ÷ 2) = 512) ] = 1024 ] - [ 320 ÷ 2 ] = 160 ] = 864
#define TwoButtonPanel2nd_YPosition ( ( YMIDDLE - (Y_CONST / 2) ) - ( TwoButtonPanel_Height / 2 ) )  // Starting 1stYPosition = [ [300 - [(600 ÷ 2) = 300] = 0 ] - [ (192 ÷ 2) = 96 ] ] = -96

////////////////////////////////////////////////////////////////////////////////////////////////////////
/// These next 5 defines are for the 4 button Panel.
/// There are 2 rows of 2 columns of Buttons.
////////////////////////////////////////////////////////////////////////////////////////////////////////
// Set Width, Height, and round rectangle radius of the buttons.
#define FourButtonPanel_Width ( 20 * Xsize )    // Allow room for 20 characters wide.
#define FourButtonPanel_Height (6 * Ysize)      //  Allow room for 6 characters high.
#define FourButtonPanel_radius 10                // The radius of the rounded rectangle.

// Set location for first button.
#define FourButtonPanel1st_XPosition ( ( XMIDDLE - (X_CONST / 4) ) - ( FourButtonPanel_Width / 2 ) )
#define FourButtonPanel1st_YPosition ( ( YMIDDLE - (Y_CONST / 4) ) - ( FourButtonPanel_Height / 2 ) )

// Set Next location for the second button
#define FourButtonPanel2nd_XPosition ( ( XMIDDLE + (X_CONST / 4) ) - ( FourButtonPanel_Width / 2 ) )
#define FourButtonPanel2nd_YPosition ( ( YMIDDLE - (Y_CONST / 4) ) - ( FourButtonPanel_Height / 2 ) )

// Set Next location for the third button
#define FourButtonPanel3rd_XPosition ( ( XMIDDLE - (X_CONST / 4) ) - ( FourButtonPanel_Width / 2 ) )
#define FourButtonPanel3rd_YPosition ( ( YMIDDLE + (Y_CONST / 4) ) - ( FourButtonPanel_Height / 2 ) )

// Set Next location for the fourth button
#define FourButtonPanel4th_XPosition ( ( XMIDDLE + (X_CONST / 4) ) - ( FourButtonPanel_Width / 2 ) )
#define FourButtonPanel4th_YPosition ( ( YMIDDLE + (Y_CONST / 4) ) - ( FourButtonPanel_Height / 2 ) )


////////////////////////////////////////////////////////////////////////////////////////////////////////
/// These next 7 defines are for the 6 button Panel.
/// There are 2 rows of 3 columns of Buttons.
////////////////////////////////////////////////////////////////////////////////////////////////////////
// Set Width, Height, and round rectangle radius of the buttons.
#define SixButtonPanel_Width ( 12 * Xsize )    // Allow room for 12 characters wide.  // (12 x 16) = 192
#define SixButtonPanel_Height (4 * Ysize)      //  Allow room for 6 characters high.  // (4 x 32) = 128
#define SixButtonPanel_radius 10                // The radius of the rounded rectangle.

// Set location for first button.
#define SixButtonPanel1st_XPosition ( ( XMIDDLE - (X_CONST / 4) ) - ( SixButtonPanel_Width / 2 ) )  // Starting 1stXPosition = [ [ (512) - [(1024 ÷ 4) = 256] = 256 ] -  [(192 ÷ 2) = 96] ] = 160
#define SixButtonPanel1st_YPosition ( ( YMIDDLE - (Y_CONST / 4) ) - ( SixButtonPanel_Height / 2 ) )  // Starting 1stYPosition = [ [300 - [(600 ÷ 4) = 150] = 150] - [ (128 ÷ 2) = 64 ] ] = 86

// Set Next location for the second button.
#define SixButtonPanel2nd_XPosition ( ( XMIDDLE - ( SixButtonPanel_Width / 2 ) ) )  // Starting 2ndXPosition = [ [ 512 ] -  [(192 ÷ 2) = 96] ] = 416
#define SixButtonPanel2nd_YPosition ( ( YMIDDLE - (Y_CONST / 4) ) - ( SixButtonPanel_Height / 2 ) )  // Starting 2ndYPosition = [ [300 - [(600 ÷ 4) = 150] = 150] - [ (128 ÷ 2) = 64 ] ] = 86

// Set Next location for the third button.
#define SixButtonPanel3rd_XPosition ( ( XMIDDLE + (X_CONST / 4) ) - ( SixButtonPanel_Width / 2 ) )  // Starting 3rdXPosition = [ [ (512) + [(1024 ÷ 4) = 256] = 768 ] -  [(192 ÷ 2) = 96] ] = 672
#define SixButtonPanel3rd_YPosition ( ( YMIDDLE - (Y_CONST / 4) ) - ( SixButtonPanel_Height / 2 ) )  // Starting 3rdYPosition = [ [300 - [(600 ÷ 4) = 150] = 150] - [ (128 ÷ 2) = 64 ] ] = 86

// Set Next location for the forth button.
#define SixButtonPanel4th_XPosition ( (XMIDDLE - (X_CONST / 4) ) - ( SixButtonPanel_Width / 2 ) )  // Starting 4thXPosition = [ [ (512) - [(1024 ÷ 4) = 256] = 256 ] -  [(192 ÷ 2) = 96] ] = 160
#define SixButtonPanel4th_YPosition ( ( YMIDDLE + (Y_CONST / 4) ) - ( SixButtonPanel_Height / 2 ) )  // Starting 4thYPosition = [ [300 + [(600 ÷ 4) = 150] = 450] - [ (128 ÷ 2) = 64 ] ] = 386

// Set Next location for the fifth button.
#define SixButtonPanel5th_XPosition ( ( XMIDDLE - ( SixButtonPanel_Width / 2 ) ) )  // Starting 5thXPosition = [ [ 512 ] -  [(192 ÷ 2) = 96] ] = 416
#define SixButtonPanel5th_YPosition ( ( YMIDDLE + (Y_CONST / 4) ) - ( SixButtonPanel_Height / 2 ) )  // Starting 5thYPosition = [ [300 + [(600 ÷ 4) = 150] = 450] - [ (128 ÷ 2) = 64 ] ] = 386

// Set Next location for the sixth button.
#define SixButtonPanel6th_XPosition ( ( XMIDDLE + (X_CONST / 4) ) - ( SixButtonPanel_Width / 2 ) )  // Starting 6thXPosition = [ [ (512) + [(1024 ÷ 4) = 256] = 768 ] -  [(192 ÷ 2) = 96] ] = 672
#define SixButtonPanel6th_YPosition ( ( YMIDDLE + (Y_CONST / 4) ) - ( SixButtonPanel_Height / 2 ) )  // Starting 5thYPosition = [ [300 + [(600 ÷ 4) = 150] = 450] - [ (128 ÷ 2) = 64 ] ] = 386


////////////////////////////////////////////////////////////////////////////////////////////////////////
/// These next 9 defines are for the 8 button Panel.
/// There are 2 rows of 4 columns of Buttons.
////////////////////////////////////////////////////////////////////////////////////////////////////////
// Set Width, Height, and round rectangle radius of the buttons.
#define EightButtonPanel_Width ( 10 * Xsize )    // Allow room for 10 characters wide.
#define EightButtonPanel_Height (6 * Ysize)      //  Allow room for 6 characters high.
#define EightButtonPanel_radius 20                // The radius of the rounded rectangle.

// This is the first row.
// Set location for first button.
#define EightButtonPanel1st_XPosition ( ( XMIDDLE - ( (X_CONST / 8) * 3 ) ) - ( EightButtonPanel_Width / 2 ) )
#define EightButtonPanel1st_YPosition ( ( YMIDDLE - (Y_CONST / 4) ) - ( EightButtonPanel_Height / 2 ) )

// Set Next location for the second button.
#define EightButtonPanel2nd_XPosition ( ( XMIDDLE - ( X_CONST / 8) ) - ( EightButtonPanel_Width / 2 ) )
#define EightButtonPanel2nd_YPosition ( ( YMIDDLE - (Y_CONST / 4) ) - ( EightButtonPanel_Height / 2 ) )

// Set Next location for the third button.
#define EightButtonPanel3rd_XPosition ( ( XMIDDLE + (X_CONST / 8) ) - ( EightButtonPanel_Width / 2 ) )
#define EightButtonPanel3rd_YPosition ( ( YMIDDLE - (Y_CONST / 4) ) - ( EightButtonPanel_Height / 2 ) )

// Set Next location for the forth button.
#define EightButtonPanel4th_XPosition ( (XMIDDLE + ( (X_CONST / 8) * 3 ) ) - ( EightButtonPanel_Width / 2 ) )
#define EightButtonPanel4th_YPosition ( ( YMIDDLE - (Y_CONST / 4) ) - ( EightButtonPanel_Height / 2 ) )

// This is the second row.
// Set Next location for the fifth button.
#define EightButtonPanel5th_XPosition ( ( XMIDDLE - ( (X_CONST / 8) * 3 ) ) - ( EightButtonPanel_Width / 2 ) )
#define EightButtonPanel5th_YPosition ( ( YMIDDLE + (Y_CONST / 4) ) - ( EightButtonPanel_Height / 2 ) )

// Set Next location for the sixth button.
#define EightButtonPanel6th_XPosition ( ( XMIDDLE - (X_CONST / 8) ) - ( EightButtonPanel_Width / 2 ) )
#define EightButtonPanel6th_YPosition ( ( YMIDDLE + (Y_CONST / 4) ) - ( EightButtonPanel_Height / 2 ) )

// Set Next location for the seventh button.
#define EightButtonPanel7th_XPosition ( ( XMIDDLE + (X_CONST / 8) ) - ( EightButtonPanel_Width / 2 ) )
#define EightButtonPanel7th_YPosition ( ( YMIDDLE + (Y_CONST / 4) ) - ( EightButtonPanel_Height / 2 ) )

// Set Next location for the eight button.
#define EightButtonPanel8th_XPosition ( ( XMIDDLE + ( (X_CONST / 8) * 3 ) ) - ( EightButtonPanel_Width / 2 ) )
#define EightButtonPanel8th_YPosition ( ( YMIDDLE + (Y_CONST / 4) ) - ( EightButtonPanel_Height / 2 ) )


////////////////////////////////////////////////////////////////////////////////////////////////////////
/// These next 13 defines are for the 12 button Panel.
/// There are 3 rows of 4 columns of Buttons.
/// Xsize is 16 pixels for the 800 x 480 tft screen.
/// Ysize is 32 pixels for the 800 x 480 tft screen.
/// Xmiddle is 399 for the 800 x 480 tft screen.
/// Ymiddle is 239 for the 800 x 480 tft screen.
/// X_const is 800 for the 800 x 480 tft screen.
/// Y_const is 480 for the 800 x 480 tft screen.
////////////////////////////////////////////////////////////////////////////////////////////////////////
// Set Width of buttons, Number of Columns, and spacing between buttons Horizontally.
#define TwelveBtPnl_NumberOfColumns ( 4 )     // This is the number of columns Horizontally.
#define TwelveBtPnl_Width ( 10 * Xsize )      // Allow room for 10 characters wide (or 160 pixels).
#define TwelveBtPnl_Width_Spacing ( ( X_CONST -  ( TwelveBtPnl_Width * TwelveBtPnl_NumberOfColumns ) ) / ( TwelveBtPnl_NumberOfColumns + 1 ) )

// Set Height of buttons, Number of Rows, and spacing between the buttons vertically.
#define TwelveBtPnl_NumberOfRows ( 3 )        // This is the number of rows vertically.
#define TwelveBtPnl_Height ( 4 * Ysize )      //  Allow room for 4 characters high (or 128 pixels).
#define TwelveBtPnl_Height_Spacing ( ( Y_CONST - ( TwelveBtPnl_Height * TwelveBtPnl_NumberOfRows ) ) / ( TwelveBtPnl_NumberOfRows + 1 ) )

// Set round rectangle radius of the buttons.
#define TwelveBtPnl_radius 20                  // The radius of the rounded rectangle.

// This is the first Row of three.
// Set location for first button.
#define TwelveBtPnl1st_XPosition ( XLEFT + TwelveBtPnl_Width_Spacing )
#define TwelveBtPnl1st_YPosition ( YTOP + TwelveBtPnl_Height_Spacing )


// Set Next location for the second button.
#define TwelveBtPnl2nd_XPosition ( XLEFT + ( ( TwelveBtPnl_Width_Spacing * 2 ) + TwelveBtPnl_Width ) )
#define TwelveBtPnl2nd_YPosition ( YTOP + TwelveBtPnl_Height_Spacing )


// Set Next location for the third button.
#define TwelveBtPnl3rd_XPosition ( XLEFT + ( ( TwelveBtPnl_Width_Spacing * 3 ) + ( TwelveBtPnl_Width * 2 ) ) )
#define TwelveBtPnl3rd_YPosition ( YTOP + TwelveBtPnl_Height_Spacing )


// Set Next location for the forth button.
#define TwelveBtPnl4th_XPosition ( XLEFT + ( XLEFT + ( ( TwelveBtPnl_Width_Spacing * 4 ) + ( TwelveBtPnl_Width * 3 ) ) ) )
#define TwelveBtPnl4th_YPosition ( YTOP + TwelveBtPnl_Height_Spacing )


// This is the Second Row of three.
// Set Next location for the fifth button.
#define TwelveBtPnl5th_XPosition ( XLEFT + TwelveBtPnl_Width_Spacing )
#define TwelveBtPnl5th_YPosition ( YTOP + ( ( TwelveBtPnl_Height_Spacing * 2 ) + TwelveBtPnl_Height ) )


// Set Next location for the sixth button.
#define TwelveBtPnl6th_XPosition ( XLEFT + ( ( TwelveBtPnl_Width_Spacing * 2 ) + TwelveBtPnl_Width ) )
#define TwelveBtPnl6th_YPosition ( YTOP + ( ( TwelveBtPnl_Height_Spacing * 2 ) + TwelveBtPnl_Height ) )


// Set Next location for the seventh button.
#define TwelveBtPnl7th_XPosition ( XLEFT + ( ( TwelveBtPnl_Width_Spacing * 3 ) + ( TwelveBtPnl_Width * 2 ) ) )
#define TwelveBtPnl7th_YPosition ( YTOP + ( ( TwelveBtPnl_Height_Spacing * 2 ) + TwelveBtPnl_Height ) )


// Set Next location for the eight button.
#define TwelveBtPnl8th_XPosition ( XLEFT + ( XLEFT + ( ( TwelveBtPnl_Width_Spacing * 4 ) + ( TwelveBtPnl_Width * 3 ) ) ) )
#define TwelveBtPnl8th_YPosition ( YTOP + ( ( TwelveBtPnl_Height_Spacing * 2 ) + TwelveBtPnl_Height ) )


// This is the Third Row of three.
// Set Next location for the ninth button.
#define TwelveBtPnl9th_XPosition ( XLEFT + TwelveBtPnl_Width_Spacing )
#define TwelveBtPnl9th_YPosition ( YTOP + ( ( TwelveBtPnl_Height_Spacing * 3 ) + ( TwelveBtPnl_Height * 2 ) ) )


// Set Next location for the tenthbutton.
#define TwelveBtPnl10th_XPosition ( XLEFT + ( ( TwelveBtPnl_Width_Spacing * 2 ) + TwelveBtPnl_Width ) )
#define TwelveBtPnl10th_YPosition ( YTOP + ( ( TwelveBtPnl_Height_Spacing * 3 ) + ( TwelveBtPnl_Height * 2 ) ) )


// Set Next location for the eleventh button.
#define TwelveBtPnl11th_XPosition ( XLEFT + ( ( TwelveBtPnl_Width_Spacing * 3 ) + ( TwelveBtPnl_Width * 2 ) ) )
#define TwelveBtPnl11th_YPosition ( YTOP + ( ( TwelveBtPnl_Height_Spacing * 3 ) + ( TwelveBtPnl_Height * 2 ) ) )


// Set Next location for the twelveth button.
#define TwelveBtPnl12th_XPosition ( XLEFT + ( XLEFT + ( ( TwelveBtPnl_Width_Spacing * 4 ) + ( TwelveBtPnl_Width * 3 ) ) ) )
#define TwelveBtPnl12th_YPosition ( YTOP + ( ( TwelveBtPnl_Height_Spacing * 3 ) + ( TwelveBtPnl_Height * 2 ) ) )


////////////////////////////////////////////////////////////////////////////////////////////////////////
/// These next 15 defines are for the 14 button Numeric Keypad Panel.
///   ____________________
///   | 8 | 9 | blank | C |
///   --------------------
///   | 4 | 5 |   6   | 7 |
///   ---------------------
///   | 0 | 1 |   2   | 3 |
///   ---------------------
///   | Enter  |    .     |
///   ---------------------
/// There are 4 rows of 4 columns of Buttons.
////////////////////////////////////////////////////////////////////////////////////////////////////////


/// Set location of the Message filled Round Rectangle.
#define NumericKeypadMessage_XPosition ( XLEFT )
#define NumericKeypadMessage_YPosition ( YTOP )
#define NumericKeypadMessage_Width ( 24 * Xsize )
#define NumericKeypadMessage_Height (2 * Ysize)
#define NumericKeypadMessage_radius 20

// Set Width, Height, and round rectangle radius of the buttons, this button will be square 64 x 64 pixels.
#define NumericKeypad_Width ( 6 * Xsize )    // Allow room for 3 characters wide.
#define NumericKeypad_Height (3 * Ysize)      //  Allow room for 1 characters high.
#define NumericKeypad_ButtonSpacing_X ( ( ( X_CONST / 2 ) - ( NumericKeypad_Width * 4 ) ) / 3 )   // Allow 48 pixels between the buttons horizontally.
#define NumericKeypad_ButtonSpacing_Y ( ( Y_CONST - ( NumericKeypad_Height * 4 ) ) / 5 )   // Allow 48 pixels between the buttons horizontally.
#define NumericKeypad_radius 20                // The radius of the rounded rectangle.

// Set Width, Height of round rectangle radius of the button, this button will be rectangle 128w x 64h pixels.
#define NumericKeypad13th_Width ( ( NumericKeypad_Width * 3 ) )    // This button is 3 buttons wide.
#define NumericKeypad13th_Height (3 * Ysize)      //  Allow room for 1 characters high.


// Set location for first button.
#define NumericKeypad1st_XPosition ( XMIDDLE)
#define NumericKeypad1st_YPosition ( YTOP + NumericKeypad_ButtonSpacing_Y )

// Set Next location for the second button.
#define NumericKeypad2nd_XPosition ( ( XMIDDLE + NumericKeypad_ButtonSpacing_X ) + ( NumericKeypad_Width ) )
#define NumericKeypad2nd_YPosition ( YTOP + NumericKeypad_ButtonSpacing_Y )

// Set Next location for the third button.
#define NumericKeypad3rd_XPosition ( ( XMIDDLE + ( NumericKeypad_ButtonSpacing_X * 2 ) ) + ( NumericKeypad_Width * 2 ) )
#define NumericKeypad3rd_YPosition ( YTOP + NumericKeypad_ButtonSpacing_Y )

// Set Next location for the forth button.
#define NumericKeypad4th_XPosition ( ( XMIDDLE + ( NumericKeypad_ButtonSpacing_X * 3 ) ) + ( NumericKeypad_Width * 3 ) )
#define NumericKeypad4th_YPosition ( YTOP + NumericKeypad_ButtonSpacing_Y )

// Set Next location for the fifth button.
#define NumericKeypad5th_XPosition ( XMIDDLE)
#define NumericKeypad5th_YPosition ( YTOP + ( NumericKeypad_ButtonSpacing_Y * 2 ) + ( NumericKeypad_Height ) )

// Set Next location for the sixth button.
#define NumericKeypad6th_XPosition ( ( XMIDDLE + NumericKeypad_ButtonSpacing_X ) + ( NumericKeypad_Width ) )
#define NumericKeypad6th_YPosition ( YTOP + ( NumericKeypad_ButtonSpacing_Y * 2 ) + ( NumericKeypad_Height ) )

// Set Next location for the seventh button.
#define NumericKeypad7th_XPosition ( ( XMIDDLE + ( NumericKeypad_ButtonSpacing_X * 2 ) ) + ( NumericKeypad_Width * 2 ) )
#define NumericKeypad7th_YPosition ( YTOP + ( NumericKeypad_ButtonSpacing_Y * 2 ) + ( NumericKeypad_Height ) )

// Set Next location for the eight button.
#define NumericKeypad8th_XPosition ( ( XMIDDLE + ( NumericKeypad_ButtonSpacing_X * 3 ) ) + ( NumericKeypad_Width * 3 ) )
#define NumericKeypad8th_YPosition ( YTOP + ( NumericKeypad_ButtonSpacing_Y * 2 ) + ( NumericKeypad_Height ) )

// Set Next location for the ninth button.
#define NumericKeypad9th_XPosition ( XMIDDLE)
#define NumericKeypad9th_YPosition ( YTOP + ( NumericKeypad_ButtonSpacing_Y * 3 ) + ( NumericKeypad_Height * 2 )  )

// Set Next location for the tenth button.
#define NumericKeypad10th_XPosition ( ( XMIDDLE + NumericKeypad_ButtonSpacing_X ) + ( NumericKeypad_Width ) )
#define NumericKeypad10th_YPosition ( YTOP + ( NumericKeypad_ButtonSpacing_Y * 3 ) + ( NumericKeypad_Height * 2 )  )

// Set Next location for the eleventh button.
#define NumericKeypad11th_XPosition ( ( XMIDDLE + ( NumericKeypad_ButtonSpacing_X * 2 ) ) + ( NumericKeypad_Width * 2 ) )
#define NumericKeypad11th_YPosition ( YTOP + ( NumericKeypad_ButtonSpacing_Y * 3 ) + ( NumericKeypad_Height * 2 )  )

// Set Next location for the twelveth button.
#define NumericKeypad12th_XPosition ( ( XMIDDLE + ( NumericKeypad_ButtonSpacing_X * 3 ) ) + ( NumericKeypad_Width * 3 ) )
#define NumericKeypad12th_YPosition ( YTOP + ( NumericKeypad_ButtonSpacing_Y * 3 ) + ( NumericKeypad_Height * 2 )  )

// Set Next location for the Thirteenth button, this is the enter button.
#define NumericKeypad13th_XPosition ( XMIDDLE + NumericKeypad_ButtonSpacing_X )
#define NumericKeypad13th_YPosition ( YTOP + ( NumericKeypad_ButtonSpacing_Y * 4 ) + ( NumericKeypad_Height * 3 )   )

// Set Next location for the Fourteenth button, this is the "." decimal point button.
#define NumericKeypad14th_XPosition ( ( XMIDDLE + ( NumericKeypad_ButtonSpacing_X * 3 ) ) + ( NumericKeypad_Width * 3 ) )
#define NumericKeypad14th_YPosition ( YTOP + ( NumericKeypad_ButtonSpacing_Y * 4 ) + ( NumericKeypad_Height * 3 )   )

/// Set location of the Answer filled Round Rectangle.
#define NumericKeypadAnswer_XPosition ( XMIDDLE - (Xsize * 20) )
#define NumericKeypadAnswer_YPosition ( YMIDDLE - Ysize )
#define NumericKeypadAnswer_Width ( 15 * Xsize )
#define NumericKeypadAnswer_Height (2 * Ysize)
#define NumericKeypadAnswer_radius 8


/*******************************************************************************************************************
 * Setting the sync provider to use for the Teensy.
 *
 *******************************************************************************************************************/
//#define timeSyncProviderTeensy
//#define timeSyncProviderGPS
#define timeSyncProviderDS3231
//#define timeSyncProviderInternet


/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
///                                             Project/System dependent defines
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/

/**********************************************************************************************************************
* CPU Restart macro
* 
**********************************************************************************************************************/
#define CPU_RESTART_ADDR (uint32_t *)0xE000ED0C
#define CPU_RESTART_VAL 0x5FA0004
#define CPU_RESTART (*CPU_RESTART_ADDR = CPU_RESTART_VAL);

/**********************************************************************************************************************
* MIN/MAX/ABS macros
*
**********************************************************************************************************************/
#define MIN(a,b)            ((a<b)?(a):(b))
#define MAX(a,b)            ((a>b)?(a):(b))
#define ABS(x)                ((x>0)?(x):(-x))


/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
///                                             UART Configurations
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/


/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
///                                             Rprintf Defines
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/

#define RPRINTF_COMPLEX

#define RPRINTF_FLOAT


/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
///                                             Variables
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/


//Do not add code below this line


#endif
