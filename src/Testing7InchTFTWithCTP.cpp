
/*************************************************************** 
 * Testing7InchTFTWithCTP.cpp, Testing7InchTFTWithCTP.h 
 * 
 * Basic test of various external periferrals using the RA8876 7" based display
 * It also has a clock display.
 ***************************************************************/
#define PROJECT_NAME "Testing7InchTFTWithCTP"

#include <Arduino.h>
#include <Testing7InchTFTWithCTP.h>


/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
///                               Instantiate classes                                                             **
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/

/*********************************************************************************************************************
* /// @brief This is for the FT5316 Touch Controller attached to the RA8876 TFT display.
*********************************************************************************************************************/

FT5316 touchPanel;  // The FT5xx6 CTP controller object called 'touchPanel'

FT5xx6_TouchRecord_TypeDef touchData;

#define FT5316ResetPin 31
#define FT5316IntPin 30

#define TPBUFFER_LENGTH 10
FT5xx6_Status_TypeDef TPStatusBuffer[TPBUFFER_LENGTH];

volatile boolean TPtouched = false;

volatile uint16_t    touchScreenCoordinatesArray[MAXTOUCHLIMIT][2];  // This array is to hold coordinates recieved from the touch controller.

volatile uint16_t    xPositionOfTouchedSpot = 0;      // This varible is for the x positon of the spot touched on the TFT touchscreen.
volatile uint16_t    yPositionOfTouchedSpot = 0;      // This varible is for the y positon of the spot touched on the TFT touchscreen.


/*********************************************************************************************************************
* /// @brief This is the instantiation for the DS3231 Clock Chip.
* /// This device lives on the One Wire (TWI) bus 0, at address 0x68.
* ///
* /// @brief This instantiates the class for reading and writing to the RTC EEPROM (AT24C32) 0 -> 0xFFF contained on
* /// DS3231 Clock Chip board.
* /// This device lives on the One Wire (TWI) bus 0, at address 0x50.
*********************************************************************************************************************/
#if defined(DS3231_INSTALLED)
    DS3231RTC DS3231Clock;
    AT24C32 eepromMemory(7);
#endif


/*********************************************************************************************************************
* /// @brief This is the instantiation for the BME680 Temperature, Humidity, and Pressure Sensor.
* /// Max 2 sensors on One Wire (TWI) bus, addresses can be:
* ///   118 or 119 Decimal == 0x76 -> 0x77  Hexidecimal.
* ///   i2c speed can be 100kHz, 400kHz or 1Mhz.
* ///   This sensor is located on the One Wire (TWI) bus 0, at address 0x77.
*********************************************************************************************************************/
#if defined(BME680_INSTALLED)
    BME680_Class BME680Sensor;  // Create an instance of the BME680 class.
    const float seaLevel = 1013.25;
#endif


/*********************************************************************************************************************
* /// @brief This is the instantiation for the TMP117 Temp Sensor Chip.
* /// Valid Addresses for TMP117 are:
* ///   max 4 sensors on one bus (TWI), addresses can be:
* ///   0x48 -> 0x4B Hexidecimal.
* ///   This sensor is located on the One Wire bus 0, at address 0x48.
*********************************************************************************************************************/
#if defined(TMP117_INSTALLED)
    TMP117 tmp117TempSen(0x48, &Wire2);  // Create instance of the TMP117 class.
#endif


/*********************************************************************************************************************
* /// @brief This is the instantiation for the TSL2561 Light Sensor (Visible spectrum and IR spectrum)
* /// @param OneWire bus.
* /// This sensor lives at address 0x29, 0x39, or 0x49 on the One Wire bus, depending on the jumpers on
* /// the board.
* /// This sensor is located on the One Wire (TWI) bus 0, set at address 0x39.
*********************************************************************************************************************/
#if defined(TSL2561_INSTALLED)
    Tsl2561 LuxSensor(Wire2);
    uint16_t scaledFull = 0, scaledIr = 0;
    uint32_t full = 0, ir = 0, milliLux = 0;
    uint8_t id;
    bool gain = 0;
    Tsl2561::exposure_t exposure;
    Tsl2561::address_t addr[] = { Tsl2561::ADDR_GND, Tsl2561::ADDR_FLOAT, Tsl2561::ADDR_VDD }; 
    bool LuxSensorPresent = false;
#endif


/*********************************************************************************************************************
* /// @brief This is the instantiation for the PMS7003 air particulate Sensor.
* /// @param This device is a Serial (RS232) device.
* /// This sensor lives at Serial Port 8.
*********************************************************************************************************************/
#if defined(PMS7003_INSTALLED)
    PMS pms7003Sensor(Serial8);

    PMS7003 pms7003Sensor = PMS7003();
    bool sensorAwake = false;
    uint8_t numberOfSentences = 0;
#endif


/*********************************************************************************************************************
* /// @brief This is the instantiation for the INA226 current, voltage, power sensor.
* /// This devices lives on the One Wire bus 0, at address 0x40 (decimal 64).
*********************************************************************************************************************/
#if defined(INA226_INSTALLED)
    INA226 WIVSensor(64, &Wire2);
#endif

/*********************************************************************************************************************
* /// @brief This is the instantiation for the SunRise/SunSet Class which calculates the time of the Sunrise and the Sunset
* /// for the local latitude and longitude.
*********************************************************************************************************************/
SunSet sun;

/* This is what I use for my home */
// TODO to get the lat, long, and DST offset from the GPS before calculating the sunrise and sunset.
volatile float LATITUDE = 38.407993;
volatile float LONGITUDE = -82.406982;
volatile int8_t DST_OFFSET = -4;

volatile int sunrise;
volatile int sunset;
volatile double civilsunrise;
volatile double civilsunset;
volatile double astrosunrise;
volatile double astrosunset;
volatile double nauticalsunrise;
volatile double nauticalsunset;
volatile double customsunrise;
volatile double customsunset;


/*********************************************************************************************************************
* These definitions are for the INA226 Voltage, Current, and Power Sensor.
*********************************************************************************************************************/
volatile float INASensorBusVoltage = 0;
volatile float INASensorShuntVoltage = 0;
volatile float INASensorCurrent = 0;
volatile float INASensorPower = 0;

volatile bool INA226Present = false;

volatile bool ShuntVoltageV = false;
volatile bool ShuntVoltagemV = false;
volatile bool ShuntVoltageuV = false;

volatile bool SensorCurrentmA = false;
volatile bool SensorCurrentuA = false;
volatile bool SensorCurrentA = false;

volatile bool SensorPowermW = false;
volatile bool SensorPoweruW = false;
volatile bool SensorPowerW = false;


/*******************************************************************************************************************
*  /// @brief This is the instantiation for the RA8876 TFT display (10" or 7") located on the SPI0 bus..
*  /// This is the form of the constructor:
*  /// RA8876_t3(CSp = 10, RSTp = 14, mosi_pin = 11, sclk_pin = 13, miso_pin = 12);
*
*   These are the Standard colors Defined in the RA8876 Class:
*       Color:         HEX Equiv:
*
*       BLACK		    0x0000
*       GRAYSCALE 	    0x0841
*       WHITE		    0xffff
*       RED			    0xf800
*       LIGHTRED	    0xfc10
*       CRIMSON		    0x8000
*       LIGHTORANGE     0xFC80
*       DARKORANGE      0xFB60
*       PINK            0xFCFF
*       YELLOW		    0xffe0
*       LIGHTYELLOW	    0xfff0
*       DARKYELLOW	    0x8400 // mustard
*       GREEN		    0x07e0
*       PALEGREEN	    0x87f0
*       DARKGREEN	    0x0400
*       BLUE		    0x001f
*       LIGHTBLUE	    0x051f
*       SKYBLUE		    0x841f
*       DARKBLUE	    0x0010
*       CYAN		    0x07ff
*       LIGHTCYAN	    0x87ff
*       DARKCYAN	    0x0410
*       MAGENTA		    0xf81f
*       VIOLET		    0xfc1f
*       BLUEVIOLET	    0x8010
*       PURPLE          0x8017
*       ORCHID		    0xA145
*       LIGHTGREY       0xB5B2
* 
*******************************************************************************************************************/

#define RA8876_CS 10
#define RA8876_RESET 14
#define BACKLITE 9  // External backlight control connected to this Arduino pin
RA8876_t3 tft = RA8876_t3(RA8876_CS, RA8876_RESET); //Using standard SPI pins

 
/*******************************************************************************************************************
* /// @brief This is the intantiation for the Ublox GPS module attached to Serial port 1.
* ///   This Class is the uBlox GPS receiver Class.
* ///   Needs:
* ///       Hardware serial port the uBlox GPS Receiver is connected to Port (1, 2, 3, 4, 5, 6, 7, 8) on Teensy.
* ///   Returns:
* ///       fix Type: 0: no fix, 1: dead reckoning only, 2: 2D-fix, 3: 3D-fix, 4: GNSS + dead reckoning combined, 5: time only fix
* ///       And much more positioning info.
*******************************************************************************************************************/
SFE_UBLOX_GNSS myGNSS;

volatile bool GPS_GNSS_Present = false;  // True means No GPS is present, false means GPS is present and working.
volatile uint8_t GPS_Not_Valid_Counter = false;  // This variable is used to count the numbers of times "No Valid Data" comes from the GPS.
volatile uint32_t GPS_GNSS_Speed = 19200;


/*******************************************************************************************************************
* /// This number is set to the number of times the GPS receive code gets a BAD_PACKET error.
*******************************************************************************************************************/
volatile uint8_t numberOfBadPackets = 0;


#if defined(USINGGPSINTERRUPT)
    bool gpsInterruptOccurred = false; // This is set true by an interrupt output on the yellow wire from the GPS module.
    uint32_t gpsInterruptCount = 0;    // This keeps track of the number of interrupts from the GPS hardware module arriving on pin 30.
    uint32_t gpsTimePulseStartMicros;  // This number is the time in Microseconds that the Interrupt came into the Teensy Pin 30.
    uint32_t gpsElaspedTimeSinceInterrupt = 0;
#endif

#define SERIAL7_RX_BUFFER_SIZE 256
DMAMEM uint8_t Serial7ReadBuffer;


//#define SERIAL1_RX_BUFFER_SIZE 256
//DMAMEM byte GPSReadBuffer[SERIAL1_RX_BUFFER_SIZE];

/*******************************************************************************************************************
* /// @brief This is the instantiation for the Periodic Timer class.
*******************************************************************************************************************/
//PeriodicTimer t1; // generate a timer from the pool (Pool: 2xGPT, 16xTMR(QUAD), 20xTCK)


/*******************************************************************************************************************
* /// IntervalTimer uses interrupts to call a function at a precise timing interval.
* /// IntervalTimer will call your function from interrupt context. Because it can interrupt your program at
* /// any moment, special design is necessary to share data with the rest of your program.
* /// Up to 4 IntervalTimer objects may be active simultaneuously.  IntervalTimer is supported only on 32 bit Teensies.
*
*******************************************************************************************************************/
// Create and Instantiate three IntervalTimer objects.
IntervalTimer oneSecondTimer;               // One Second Timer Interrupt.
IntervalTimer oneHundredMillisecTimer;      // One Hundred Millisecond Timer Interrupt.
IntervalTimer fiveMillisecTimer;            // Five Millisecond Timer Interrupt.


/*******************************************************************************************************************
* /// @brief This is the Watch Dog Timer for the Teensy 4.x
*
*******************************************************************************************************************/
WDT_T4<WDT1> wdt;

WDT_timings_t config;


/*******************************************************************************************************************
* /// @brief  This is LittleFS file system created in the QSPI RAM for the Teensy 4.x
* This is used to store an entire days logging data before moving it to the SD card at Midnight
*******************************************************************************************************************/

LittleFS_RAM qspiRamFileSystem;  // This is the QSPI Ram Chip soldered to the back of the Teensy 4.1.
EXTMEM char qspiRamDiskBuffer[1024 * 1024];  // This allocates 1Mb of the PSRAM for the RAM disk.

File qspiRamDataFile;  // This File object is for the RAMDisk Destination File where the data will be stored.
File qspiRamDirectory;  // This file object is for the RAMDisk Destination Directory where the Destination File would be created.

uint32_t qspiRamFileSystem_SIZE = (1024 * 1024); // probably more than enough...
uint64_t fileLength = 0; // This is the size of the file in the File System, used for status checks.

// Various Globals
const uint32_t lowOffset = 'a' - 'A';
const uint32_t lowShift = 13;
uint32_t errsLFS = 0, warnLFS = 0; // Track warnings or Errors
uint32_t lCnt = 0, LoopCnt = 0; // loop counters
uint64_t rdCnt = 0, wrCnt = 0; // Track Bytes Read and Written
int filecount = 5;
int loopLimit = 0; // -1 continuous, otherwise # to count down to 0
bool pauseDir = false;  // Start Pause on each off
bool showDir =  false;  // false Start Dir on each off
bool bDirVerify =  false;  // false Start Dir on each off
bool bWriteVerify = true;  // Verify on Write Toggle
bool bAutoFormat =  false;  // false Auto formatUnused() off
bool bCheckFormat =  false;  // false CheckFormat
bool bCheckUsed =  false;  // false CheckUsed
uint32_t res = 0; // for formatUnused

uint32_t record_count = 0;
bool write_data = false;

char FileNameChars[50];  // Declare a Char Array for the File Name of the LittleFS data file.
int NumChars = 0;  // This is the Number of characters in the file name.

char NewFileNameChars[50];
int NewFileNameNumChars = 0;  // This is the Number of characters in the new file name.
int NewfileNameDay = 1;         // This is a temporary fix to change the day of the month for testing.

const char RamDiskName[] = "TeensyRAMDisk";

char dataFileLine[500];  // This character array is for each record in the data file (Excel Row).
int numOfCharsInRecord = 0;  // This is the number of characters in each record of the data file (Excel Row).
uint32_t NumOfCharsWritten = 0;  // This is the Number of Characters written to the file when printing to the file.
uint64_t SizeOfCurrentFile = 0;

bool noLittleFS;  // This flag indicates whether or not the LittleFS file system is present and initialized.
bool diskFull = false;
bool success = 0;
volatile bool qspiRamDataFilePresent = false;
uint32_t index_sdio_storage = -1;

uint32_t spaceAvailToWrite = 0;
bool noDir = false;

uint64_t charsSpaceRemaingInFileSys = 0;


/*******************************************************************************************************************
* /// @brief  This is MTP (Mass Transfer Protocol) for the Teensy 4.x
*
*******************************************************************************************************************/

//MTPStorage storage;  // Add in MTPD objects

// Adjust these for amount of disk space used in iterations
#define MAXNUM 10     // Number of files : ALPHA A-Z is MAX of 26, less for fewer files
#define NUMDIRS 5    // Number of Directories to use 0 is Rootonly
#define BIGADD 2024  // bytes added each pass - bigger will quickly consume more space
#define SUBADD 512   // bytes added each pass (*times file number)
#define MAXFILL 2048 // 66000	// ZERO to disable :: Prevent iterations from over filling - require this much free

// These can likely be left unchanged
#define MYBLKSIZE 2048    // 2048
#define SLACK_SPACE 40960 // allow for overhead slack space :: WORKS on FLASH {some need more with small alloc units}
uint32_t DELSTART = 3;    // originally was 3 + higher bias more to writes and larger files - lower odd
#define DELDELAY 0        // delay before DEL files : delayMicroseconds
#define ADDDELAY 0        // delay on ADD FILE : delayMicroseconds


/**************************************************************************************************************************************
 * /// @brief  This is the SD class for the Teensy 4.x
 *
 * SDPath Paths and Working Directories:
 *
 *  Relative paths in %SdFat are resolved in a manner similar to Windows DOS and Most UNIX/Linux Systems.
 *
 *  Each instance of SdFat32, SdExFat, and SdFs has a current directory.
 *  This directory is called the volume working directory, (vwd), Initially this directory is the root directory for the volume.
 *
 *  The volume working directory is changed by calling the chdir(path).
 *
 *  The call sd.chdir("/2014") will change the volume working directory for sd to "/2014", assuming "/2014" exists.
 *
 *  Relative paths for member functions are resolved by starting at the volume working directory.
 *
 *  For example, the call sd.mkdir("April") will create the directory "/2014/April" assuming the volume working directory is "/2014".
 *
 *  There is a current working directory, (cwd), that is used to resolve paths for file.open() calls.
 *
 *  For a single SD card, the current working directory is always the volume working directory for that card.
 *
 *  For multiple SD cards the current working directory is set to the volume working directory of a card by calling the chvol() member function.
 *
 *  The chvol() call is like the Windows \<drive letter>: command.
 *
 *  The call sd2.chvol() will set the current working directory to the volume working directory for sd2.
 *
 *  If the volume working directory for sd2 is "/music" the call file.open("BigBand.wav", O_READ);  will open "/music/BigBand.wav" on sd2.
 *
 ****************************************************************************************************************************************/

#define USE_BUILTIN_SDCARD

// Add in SD objects
//SDClass sdSDIO;

File rootDirectory;                 // This file object is for the SD Card Destination Root directory (/).
File sdCardDestinationDirectory;    // This File object is for the SD Card Destination Directory where the Destination File will be created.

File SDCardrootDirectory = NULL;    // This file object is for the SD Card Source Root directory (/).
File SDCardDataFile = NULL;         // This File object is for the SD Card Source File.
File sdCardSourceDirectory = NULL;  // This File object is for the SD Card Source Directory.
/*
const char SDDataDirectory[] = "EnvironmentalData";
char sdCardDestDirectory[25];  // This is the Destination directory on the SD Card with a / appended.
volatile bool sdCardRootDirectoryPresent = false;
volatile bool sdCardDestDirectoryPresent = false;

char sdCardDestFileName[25];  // This is the Destination File Name on the SD Card.
const char sdCardDiskName[] = "TeensySDCard";
volatile bool sdCardDestFileNamePresent = false;
volatile bool sdCardDestDirectoryOpen = false;

volatile uint64_t sourceFileLength = 0; // This is the size of the Source file in the SD Card File System.

const char sdCardSourceDir[] = "CLKSNDS";  // These sounds are 16 bit PCM Stereo.
const char FileTick[] = "TICKST.wav";
const char FileTock[] = "TOCKST.wav";
const char FileBong[] = "BONG.wav";
const char FileChimesOnTheHour[] = "CHIMES00.wav";
const char FileChimesAt15Min[] = "CHIMES15.wav";
const char FileChimesAtTheHalfHour[] = "CHIMES30.wav";
const char FileChimesAt45Min[] = "CHIMES45.wav";

const char FileTickFR[] = "/CLKSNDS/TICKST.wav";
const char FileTockFR[] = "/CLKSNDS/TOCKST.wav";
const char FileBongFR[] = "/CLKSNDS/BONG.wav";
const char FileChimesOnTheHourFR[] = "/CLKSNDS/CHIMES00.wav";
const char FileChimesAt15MinFR[] = "/CLKSNDS/CHIMES15.wav";
const char FileChimesAtTheHalfHourFR[] = "/CLKSNDS/CHIMES30.wav";
const char FileChimesAt45MinFR[] = "/CLKSNDS/CHIMES45.wav";

int myfs_index = 0;
uint32_t index_sdio_storage = -1;
uint32_t index_ramDisk_storage = -1;
bool sdio_previously_present;
bool ramDisk_previously_present = 0;

volatile bool sdCardSourceRootDirectoryPresent = false;
volatile bool sdCardSourceDirectoryPresent = false;
volatile bool sdCardSourceDirectoryOpen = false;
volatile bool sdCardSourceFilePresent = false;
volatile bool sdCardSourceFileOpen = false;
*/


/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/// Define global variables, structures and constants:
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/

/// @brief These variables are for the eeprom Memory, they are the various locations in EEPROM where important info is stored.
const uint16_t rainMemoryLocation = 0x100;
const uint16_t TempCalOffsetLocation = 0x110;
const uint16_t MCP9808TempCalOffsetLocation = 0x120;
const uint16_t TimeZoneSettingLocation = 0x130;
const uint16_t SleepTimeEEPROMMemoryLocation = 0x140;
const uint16_t WakeTimeEEPROMMemoryLocation = 0x150;
const uint16_t DayTimeScreenIntensityEEPROMMemoryLocation = 0x160;
const uint16_t NiteTimeScreenIntensityEEPROMMemoryLocation = 0x170;
const uint16_t LatitudeEEPROMMemoryLocation = 0x180;
const uint16_t LongitudeEEPROMMemoryLocation = 0x190;
const uint16_t OffsetHoursEEPROMMemoryLocation = 0x1a0;


/// These variables are for the measurement of the system sensors (MCP9808, BME680, and the TMP117).
volatile bool noBME680 = true, noTMP117 = true, noTSL2561 = true;

volatile float tmp117Temperature = 0;  // This is the temperature read from the TMP117 Temp sensor.

volatile bool BME680CalibrateFlag = false;

uint16_t StatuslineDisplayTime = 200;  // Setup status line display time delay.
uint16_t MainLoopStatuslineDisplayTime = 50;

// This boolean is for the indication of the status of the TFT present or not.
volatile bool noTFT = true;  // True indicates no TFT present.

int w, h;  // These are the defined width and height that is used to calculate the size of the TFT screen.

/*******************************************************************************************************************
 * /// @brief These variables are for the TimeZone functions.
 *******************************************************************************************************************/
// New Zealond Standard Time Zone ()
TimeChangeRule NDST = {"nzDST", First, Sun, Oct, 2, -660};   // UTC - 11 hours
TimeChangeRule NST = {"nwzST", First, Sun, Apr, 3, 720};      // UTC + 12 hours
Timezone nzTZ(NDST, NST);

// Solomon Standard Time Zone ()
TimeChangeRule SDST = {"slDST", First, Sun, Oct, 2, 720};    // UTC + 12 hours
TimeChangeRule SST = {"slnST", First, Sun, Apr, 3, 660};      // UTC + 11 hours
Timezone soIT(SDST, SST);

// Australia Central Time Zone ()
TimeChangeRule ACDST = {"acDST", First, Sun, Oct, 2, 630};  // UTC + 10:30 hours
TimeChangeRule ACT = {"aucST", First, Sun, Apr, 3, 570};      // UTC + 9:30 hours
Timezone ausCT(ACDST, ACT);

// Australia Eastern Time Zone (Sydney, Melbourne)
TimeChangeRule AEDST = {"aeDST", First, Sun, Oct, 2, 660};  // UTC + 11 hours
TimeChangeRule AET = {"aueST", First, Sun, Apr, 3, 600};      // UTC + 10 hours
Timezone ausET(AEDST, AET);

// Japan Standard Time (Tokyo).
TimeChangeRule JDST = {"jpDST", First, Sun, Mar, 2, 600};     // UTC + 10 hours.
TimeChangeRule JST = {"jpnST", First, Sun, Oct, 2, 540};      // UTC + 9 hours.
Timezone jpTZ(JDST, JST);

// China Standard Time (Bejing).
TimeChangeRule CTDST = {"chDST", First, Sun, Mar, 2, 540};    // UTC + 9 hours.
TimeChangeRule CTT = {"chiST", First, Sun, Oct, 2, 480};      // UTC + 8 hours.
Timezone chTZ(CTDST, CTT);

// Vietnam Standard Time (Hanoi).
TimeChangeRule VDST = {"vnDST", First, Sun, Mar, 2, 480};      // UTC + 8 hours.
TimeChangeRule VNST = {"vtnST", First, Sun, Oct, 2, 420};      // UTC + 7 hours.
Timezone vmTZ(VDST, VNST);

// Bangladesh Standard Time ().
TimeChangeRule BSDST = {"bgDST", First, Sun, Mar, 2, 420};    // UTC + 7 hours.
TimeChangeRule BST = {"bghST", First, Sun, Oct, 2, 360};      // UTC + 6 hours.
Timezone bgTZ(BSDST, BST);

// India Standard Time (New Delhi).
TimeChangeRule ISDST = {"inDST", First, Sun, Mar, 2, 390};    // UTC + 6:30 hours.
TimeChangeRule IST = {"indST", First, Sun, Oct, 2, 330};      // UTC + 5:30 hours.
Timezone inTZ(ISDST, IST);

// Pakistan Lahore Standard Time ().
TimeChangeRule PLDST = {"plDST", First, Sun, Mar, 2, 360};    // UTC + 6 hours.
TimeChangeRule PLT = {"pltST", First, Sun, Oct, 2, 300};      // UTC + 5 hours.
Timezone pkTZ(PLDST, PLT);

// Near East Standard Time ().
TimeChangeRule NEDST = {"neDST", First, Sun, Mar, 2, 540};    // UTC + 5 hours.
TimeChangeRule NET = {"netST", First, Sun, Oct, 2, 480};      // UTC + 4 hours.
Timezone neTZ(NEDST, NET);

// Middle East Standard Time ().
TimeChangeRule MEDST = {"meDST", First, Sun, Mar, 2, 270};    // UTC + 4:30 hours.
TimeChangeRule MET = {"metST", First, Sun, Oct, 2, 210};      // UTC + 3:30 hours.
Timezone meTZ(MEDST, MET);

// Eastern Afica Standard Time ().
TimeChangeRule EADST = {"eaDST", First, Sun, Mar, 2, 240};    // UTC + 4 hours.
TimeChangeRule EAT = {"eatST", First, Sun, Oct, 2, 180};      // UTC + 3 hours.
Timezone eaTZ(EADST, EAT);

// Moscow Standard Time (MSK, does not observe DST)
TimeChangeRule msk = {"ruMSK", First, Sun, Mar, 1, 180}; // UTC + 3, Russia Standard Time
Timezone tzMSK(msk,msk);

// Eastern European Time (Athens, Kiev)
TimeChangeRule EEST = {"EEDST", First, Sun, Mar, 2, 180};    // UTC + 3, Eastern European Summer Time
TimeChangeRule EET = {"eetST", First, Sun, Oct, 3, 120};     // UTC + 2, Eastern European Standard Time
Timezone eeTZ(EEST, EET);

// Central European Time (Frankfurt, Paris, Rome)
TimeChangeRule CEST = {"ceDST", First, Sun, Mar, 2, 120};    // Central European Summer Time
TimeChangeRule CET = {"cetST", First, Sun, Oct, 3, 60};      // Central European Standard Time
Timezone ceTZ(CEST, CET);

// United Kingdom (London, Belfast)
TimeChangeRule BDST = {"ukDST", First, Sun, Mar, 1, 60};       // British Summer Time
TimeChangeRule GMT = {"ukGMT", First, Sun, Oct, 2, 0};         // Standard Time
Timezone UK(BDST, GMT);

// UTC
TimeChangeRule utcRule = {"UTC", First, Sun, Mar, 1, 0}; // UTC
Timezone UTC(utcRule,utcRule);

// Eastern Atlantic Time Zone ( Cape Verde )
TimeChangeRule eaDST = {"eaDST", First, Sun, Mar, 2, -120};    // UTC - 2 hours
TimeChangeRule eaT = {"eatST", First, Sun, Nov, 2, -60};       // UTC - 1 hours
Timezone ealtTZ(eaDST, eaT);

// Brazil Eastern Standard Time (Fortaleza).
TimeChangeRule BEDST = {"BEDST", First, Sun, Oct, 2, -180};  // UTC - 3 hours.
TimeChangeRule BET = {"BrEST", First, Sun, Oct, 2, -120};      // UTC - 2 hours.
Timezone beTZ(BEDST, BET);

// Argentina Time Zone (Buenos Aires, Montevideo, Rio de Janerio )
TimeChangeRule AGT = {"ArGST", First, Sun, Jan, 2, -180};         // UTC - 3 hours
Timezone agTZ(AGT,AGT);

// Atlantic Time Zone ( San Juan, Puerto Rico )
TimeChangeRule ATDST = {"ATDST", First, Sun, Mar, 2, -180};    // UTC - 3 hours
TimeChangeRule ATST = {"ATST", First, Sun, Nov, 2, -240};      // UTC - 4 hours
Timezone atTZ(ATDST, ATST);

// US Eastern Time Zone (New York, Detroit)
TimeChangeRule usEDT = {"EDST", First, Sun, Mar, 2, -240};        // UTC - 4 hours
TimeChangeRule usEST = {"usEST", First, Sun, Nov, 2, -300};       // UTC - 5 hours
Timezone usET(usEDT, usEST);

// US Central Time Zone (Chicago, Houston)
TimeChangeRule usCDT = {"CDST", First, Sun, Mar, 2, -300};        // UTC - 5
TimeChangeRule usCST = {"usCST", First, Sun, Nov, 2, -360};       // UTC - 6
Timezone usCT(usCDT, usCST);

// US Mountain Time Zone (Denver, Salt Lake City)
TimeChangeRule usMDT = {"MDST", First, Sun, Mar, 2, -360};        // UTC - 6
TimeChangeRule usMST = {"usMST", First, Sun, Nov, 2, -420};       // UTC - 7
Timezone usMT(usMDT, usMST);

// Arizona is US Mountain Time Zone but does not use DST
Timezone usAZ(usMST,usMST);  // UTC - 7

// US Pacific Time Zone (Las Vegas, Los Angeles)
TimeChangeRule usPDT = {"PDST", First, Sun, Mar, 2, -420};        // UTC - 7
TimeChangeRule usPST = {"usPST", First, Sun, Nov, 2, -480};       // UTC - 8
Timezone usPT(usPDT, usPST);

// Alaska Time Zone (Nome)
TimeChangeRule ADST = {"ADST", First, Sun, Mar, 2, -480};         // UTC - 8
TimeChangeRule AST = {"usAST", First, Sun, Nov, 2, -540};         // UTC - 9
Timezone alTZ(ADST, AST);

// Hawaii is Hawaiian Time Zone but does not use DST
TimeChangeRule usHST = {"usHST", First, Sun, Mar, 1, -600}; // UTC - 10 (no daylight saving time).
Timezone usHT(usHST,usHST);

// Midway Islands Time Zone ()
TimeChangeRule MIDST = {"MIDST", First, Sun, Mar, 2, -600};       // UTC - 10
TimeChangeRule MIT = {"MIIST", First, Sun, Nov, 2, -660};         // UTC - 11
Timezone miTZ(MIDST, MIT);


Timezone* timezones[] = { &nzTZ, &soIT, &ausCT, &ausET, &jpTZ, &chTZ, &vmTZ, &bgTZ, &inTZ, &pkTZ, &neTZ, &meTZ, &eaTZ, &tzMSK, &eeTZ, &ceTZ, &UK, &UTC, &ealtTZ, &beTZ, &agTZ, &atTZ, &usET, &usCT, &usMT, &usAZ, &usPT, &alTZ, &usHT, &miTZ };  // 30 (0-> 29) total time zones

Timezone* tz;  //pointer to the time zone.
TimeChangeRule* tcr;  //pointer to the time change rule struct, use to get TZ abbrev
uint8_t tzIndex = 15;  //indexes the timezones[] array, start with Central European Time.

volatile bool UTCTimeCorrected = false;


/*******************************************************************************************************************
* This Variable is set to the GPS Completion Code to indicate whether or not the GPS data has been properly received
* or not.
*******************************************************************************************************************/
gpsCompletionCodes gpsCodes;  // These are the Return codes from the GPS device to determine errors or good data.

/*******************************************************************************************************************
* This Flag is set to indicate it is time to update the Master Clock (DS3231) with the time from the GPS Clock.
*******************************************************************************************************************/
volatile bool updateGPSFlag = false;


/*******************************************************************************************************************
* This Variable is set to the color of the Dot at the Top Middle of the TFT to indicate whether of not the DS3231
* Clock has been set to the GPS Clock accuracy.
*******************************************************************************************************************/
volatile dotColorSelection statusDotColor = DOT_NONE;  // This varible holds the color of the RTC corrected by GPS Status Dot.


/*******************************************************************************************************************
 * Usage with 32-Bit "time_t"
 * Time uses a special time_t variable type, which is the number of seconds elapsed since 1970.
 * Using time_t lets you store or compare times as a single number, rather that dealing with 6 numbers and details
 * like the number of days in each month and leap years.
 *
 *******************************************************************************************************************/
time_t lastTimeSetByClock = 0;  // This time is set by the clock reading routine.
tmElements_t tm;                // Create a TimeElements struct for the time data to be fetched from the DS3231 IC.
DateTimeFields DateTimeFlds;    // Create a DateTimeFields struct for the time and date data, this is slightly different than TimeElements.
/*
When using the new DateTimeFields in MTP, please keep in mind it is slightly different than TimeElements. It follows C
library struct tm format. The month is 0-based, not 1-12 as in TimeElements. The year is offset by 1900, not 1970.

Code:
 DateTimeFields follows C library "struct tm" convention, but uses much less memory
*/

/*
typedef struct 
{
        uint8_t sec;   // 0-59
        uint8_t min;   // 0-59
        uint8_t hour;  // 0-23
        uint8_t wday;  // 0-6, 0=sunday
        uint8_t mday;  // 1-31
        uint8_t mon;   // 0-11
        uint8_t year;  // 70 -> 206, 70=1970, 206=2106
} DateTimeFields;
*/


/*******************************************************************************************************************
 * This Variable is for determining whether or not the Teensy Clock has been set (true) or not (false).
 *******************************************************************************************************************/
volatile bool pctime = false;


/*******************************************************************************************************************
 * These definitions are for the Clock functions.
 *******************************************************************************************************************/
// Define array for Clockface:
int16_t clockPos[3] = {0, 0, 50}; //x size, y size, r Radius

// Define array for Time in hours, minutes, and seconds.
uint8_t currentTime[3] = {12, 30, 0}; //hh, mm, ss

// Define a variable for the Day of the Week.
uint8_t currentDayOfWeek = 0;

// Define array for Day, Month, and Year.
int currentDate[3] = {1, 1, 2022}; // Day, Month, Year

// Define colors for background, face, hh hand, mm hand, and ss hand.
const uint16_t clockColors[5] = {BLACK, BLACK, CYAN, GREEN, RED};

// Define array with positions for hour hand X, hour hand Y, minute hand X, minute hand Y, second hand X, second hand Y
uint16_t oldPos[6] = {0, 0, 0, 0, 0, 0};

bool century = false;
bool h12Flag = false;
bool pmFlag = false;
byte alarmDay, alarmHour, alarmMinute, alarmSecond, alarmBits;
bool alarmDy, alarmH12Flag, alarmPmFlag;

volatile byte timeToDimTheScreen = 23;      // This is the time of day to dim the screen for night viewing.
volatile byte TimeToWakeTheScreen = 7;      // This is the time of day to set the screen to full brightness.
volatile bool coldStart = true;
volatile bool nightTimeFlag = false;        // This means it is day time, set true for night time.
volatile bool itsMidnight = false;          // This flag means that the clock just struck midnight.
volatile bool finishedPreferences = false;  // This flag means that the preferences sections has just finished.
volatile bool startUp = true;               // This flag means that the system has just started up.
volatile bool colorChangeOccured = false;    // This flag means that the screen color changed just occured.
volatile bool preferencesInProgressFlag = false;

volatile bool fiveMSFlag = false;
volatile bool oneHundredMSFlag = false;
volatile bool oneSecFlag = false;
volatile uint16_t twoSecCount = 0;
volatile uint16_t tenSecCount = 0;
volatile uint16_t thirtySecCount = 0;
volatile uint16_t twoMinuteCount = 0;
volatile uint16_t fourMinutethirtyCount = 0;
volatile bool fourMinuteCountComplete = false;
volatile uint16_t fiveMinuteCount = 0;
volatile bool fiveMinuteCountComplete = false;
volatile uint16_t twelveHourCount = 0;
//volatile uint32_t twentyFourHourCount = 0;

volatile uint16_t textXsize = 0;
volatile uint16_t fontXsize = 0;  // This is the Horizontal size of the current Font.
volatile uint16_t Twidth = 0;
    
volatile uint16_t textYsize = 0;
volatile uint16_t fontYsize = 0;  // This is the Vertical size of the current font.
volatile uint16_t Theight = 0;

volatile bool externalFont = false;  // If using external font set this to true.
volatile uint16_t externalFontWidth = 0;  // If using external font set this to the width.
volatile uint16_t externalFontHeight = 0;  // If using external font set this to the heigth.

// Array of Simple RA8876 Basic Colors
PROGMEM uint16_t myColors[] =
{
    0x0000,
    0xffff,
    0xf800,
    0xfc10,
    0x8000,
    0x07e0,
    0x87f0,
    0x0400,
    0x001f,
    0x051f,
    0x841f,
    0x0010,
    0xffe0,
    0xfff0,
    0x8400,
    0x07ff,
    0x87ff,
    0x0410,
    0xf81f,
    0xfc1f,
    0x8010,
    0xA145
};


/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/// Prototypes
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/

// NONE


/*******************************************************************************************************************
 * These are the defintions of the UBX_NAV_PVT_data_t data Struct:
 * 
 * iTOW; // GPS time of week of the navigation epoch: ms
 * year; // Year (UTC)
 * month; // Month, range 1..12 (UTC)
 * day;   // Day of month, range 1..31 (UTC)
 * hour;  // Hour of day, range 0..23 (UTC)
 * min;   // Minute of hour, range 0..59 (UTC)
 * sec;   // Seconds of minute, range 0..60 (UTC)
 * 
 * validDate : 1;     // 1 = valid UTC Date
 * validTime : 1;     // 1 = valid UTC time of day
 * fullyResolved : 1; // 1 = UTC time of day has been fully resolved (no seconds uncertainty).
 * validMag : 1;      // 1 = valid magnetic declination
 *
 * tAcc;   // Time accuracy estimate (UTC): ns
 * nano;    // Fraction of second, range -1e9 .. 1e9 (UTC): ns
 * fixType; // GNSSfix Type:
 *                          0: no fix
 *                          1: dead reckoning only
 *                          2: 2D-fix
 *                          3: 3D-fix
 *                          4: GNSS + dead reckoning combined
 *                          5: time only fix
 *
 * gnssFixOK : 1; // 1 = valid fix (i.e within DOP & accuracy masks)
 * diffSoln : 1;  // 1 = differential corrections were applied
 * psmState : 3;
 * headVehValid : 1; // 1 = heading of vehicle is valid, only set if the receiver is in sensor fusion mode
 * carrSoln : 2;     // Carrier phase range solution status:
                                // 0: no carrier phase range solution
                                // 1: carrier phase range solution with floating ambiguities
                                // 2: carrier phase range solution with fixed ambiguities
 *
 * reserved : 5;
 * confirmedAvai : 1; // 1 = information about UTC Date and Time of Day validity confirmation is available
 * confirmedDate : 1; // 1 = UTC Date validity could be confirmed
 * confirmedTime : 1; // 1 = UTC Time of Day could be confirmed
 *
 * numSV;    // Number of satellites used in Nav Solution
 * lon;      // Longitude: deg * 1e-7
 * lat;      // Latitude: deg * 1e-7
 * height;   // Height above ellipsoid: mm
 * hMSL;     // Height above mean sea level: mm
 * hAcc;    // Horizontal accuracy estimate: mm
 * vAcc;    // Vertical accuracy estimate: mm
 * velN;     // NED north velocity: mm/s
 * velE;     // NED east velocity: mm/s
 * velD;     // NED down velocity: mm/s
 * gSpeed;   // Ground Speed (2-D): mm/s
 * headMot;  // Heading of motion (2-D): deg * 1e-5
 * sAcc;    // Speed accuracy estimate: mm/s
 * headAcc; // Heading accuracy estimate (both motion and vehicle): deg * 1e-5
 * pDOP;    // Position DOP * 0.01
 *
 * invalidLlh : 1; // 1 = Invalid lon, lat, height and hMSL
 *
 * reserved1[5];
 * headVeh; // Heading of vehicle (2-D): deg * 1e-5
 * magDec;  // Magnetic declination: deg * 1e-2
 * magAcc; // Magnetic declination accuracy: deg * 1e-2
 *
*/

// Callback: printPVTdata will be called when new valid NAV PVT data arrives
// See u-blox_structs.h for the full definition of UBX_NAV_PVT_data_t
//         _____  You can use any name you like for the callback. Use the same name when you call setAutoPVTcallback
//        /                  _____  This _must_ be UBX_NAV_PVT_data_t
//        |                 /               _____ You can use any name you like for the struct
//        |                 |              /
//        |                 |              |
void printPVTdata(UBX_NAV_PVT_data_t *ubxDataStruct)
{
    //Serial.print(F("."));  // Print period every time this sub is called.

    // This section copies the GPS info from the library struct (which is very volitle) to the local struct.
    /*********************************************************************************
    * GNSSfix Type:
    *   0: no fix
    *   1: dead reckoning only
    *   2: 2D-fix
    *   3: 3D-fix
    *   4: GNSS + dead reckoning combined
    *   5: time only fix
    *********************************************************************************/
    gpsUBXDataStruct.fixType = myGNSS.packetUBXNAVPVT->data.fixType;            // Get the fix type from the Struct.
    //gpsUBXDataStruct.fixType = ubxDataStruct->fixType;                          // Get the fix type from the Struct.

    gpsUBXDataStruct.hour = myGNSS.packetUBXNAVPVT->data.hour;                  // Copy the hours to local struct.
    // gpsUBXDataStruct.hour = ubxDataStruct->hour;                               // Copy the hours to local struct.

    gpsUBXDataStruct.min = myGNSS.packetUBXNAVPVT->data.min;                    // Copy the minutes to local struct.
    //gpsUBXDataStruct.min = ubxDataStruct->min;                                  // Copy the minutes to local struct.

    gpsUBXDataStruct.sec = myGNSS.packetUBXNAVPVT->data.sec;                    // Copy the seconds to local struct.
    //gpsUBXDataStruct.sec = ubxDataStruct->sec;                                  // Copy the seconds to local struct.

    gpsUBXDataStruct.iTOW = myGNSS.packetUBXNAVPVT->data.iTOW % 1000;           // Copy the milliseconds to local struct with adjustments.
    //gpsUBXDataStruct.iTOW = ubxDataStruct->iTOW % 1000;

    gpsUBXDataStruct.tAcc = myGNSS.packetUBXNAVPVT->data.tAcc;                  // Copy the tAcc to local struct.
    //gpsUBXDataStruct.tAcc = ubxDataStruct->tAcc;                                // Copy the tAcc to local struct.

    gpsUBXDataStruct.nano = myGNSS.packetUBXNAVPVT->data.nano;                  // Copy the nano seconds to local struct.
    //gpsUBXDataStruct.nano = ubxDataStruct->nano;                                // Copy the nano seconds to local struct.

    gpsUBXDataStruct.month = myGNSS.packetUBXNAVPVT->data.month;                // Copy the month to local struct.
    //gpsUBXDataStruct.month = ubxDataStruct->month;                              // Copy the month to local struct.

    gpsUBXDataStruct.day = myGNSS.packetUBXNAVPVT->data.day;                    // Copy the day to local struct.
    //gpsUBXDataStruct.day = ubxDataStruct->day;                                  // Copy the day to local struct.

    gpsUBXDataStruct.year = myGNSS.packetUBXNAVPVT->data.year;                  // Copy the year to local struct.
    //gpsUBXDataStruct.year = ubxDataStruct->year;                                // Copy the year to local struct.

    gpsUBXDataStruct.lat = ((float)myGNSS.packetUBXNAVPVT->data.lat / 10000000l); // Copy the latitude to local struct with adjustments.
    //gpsUBXDataStruct.lat = ((float)ubxDataStruct->lat / 10000000l);             // Copy the latitude to local struct with adjustments.

    gpsUBXDataStruct.lon = ((float)myGNSS.packetUBXNAVPVT->data.lon / 10000000l); // Copy the longitude to local struct with adjustments.
    //gpsUBXDataStruct.lon = ((float)ubxDataStruct->lon / 10000000l);             // Copy the longitude to local struct with adjustments.

    gpsUBXDataStruct.hMSL = ((float)myGNSS.packetUBXNAVPVT->data.hMSL * 0.00328084F);         // Copy the height above mean sea level to local struct with adjustments.
    //gpsUBXDataStruct.hMSL = ((float)ubxDataStruct->hMSL * 0.00328084F);         // Copy the height above mean sea level to local struct with adjustments.

    gpsUBXDataStruct.numSV = myGNSS.packetUBXNAVPVT->data.numSV;                // Copy the number of Sats for fix to local struct.
    //gpsUBXDataStruct.numSV = ubxDataStruct->numSV;                              // Copy the number of Sats for fix to local struct.

    gpsUBXDataStruct.validTime = myGNSS.packetUBXNAVPVT->data.valid.bits.validTime; // Copy the Validity Code for Time to local struct.
    //gpsUBXDataStruct.validTime = ubxDataStruct->valid.bits.validTime;           // Copy the Validity Code for Time to local struct.

    gpsUBXDataStruct.validDate = myGNSS.packetUBXNAVPVT->data.valid.bits.validDate; // Copy the Validity Code for Date to local struct.
    //gpsUBXDataStruct.validDate = ubxDataStruct->valid.bits.validDate;           // Copy the Validity Code for Date to local struct.

    gpsUBXDataStruct.fullyResolved = myGNSS.packetUBXNAVPVT->data.valid.bits.fullyResolved; // Copy the Validity Code for fully Resolved to local struct.
    //gpsUBXDataStruct.fullyResolved = ubxDataStruct->valid.bits.fullyResolved;   // Copy the Validity Code for fully Resolved to local struct.

    gpsUBXDataStruct.gSpeed = ((float)myGNSS.packetUBXNAVPVT->data.gSpeed * 0.001F); // Copy the Speed (In mm/sec, so convert to m/sec) to local struct.
    //gpsUBXDataStruct.gSpeed = ((float)ubxDataStruct->gSpeed * 0.001F);          // Copy the Speed (In mm/sec, so convert to m/sec) to local struct.

    gpsUBXDataStruct.headMot = myGNSS.packetUBXNAVPVT->data.headMot;            // Copy the Heading of Motion to local struct.
    //gpsUBXDataStruct.headMot = ubxDataStruct->headMot;                          // Copy the Heading of Motion to local struct.

    gpsUBXDataStruct.headVeh = myGNSS.packetUBXNAVPVT->data.headVeh;            // Copy the Vehicle Heading to local struct.
    //gpsUBXDataStruct.headVeh = ubxDataStruct->headVeh;                          // Copy the Vehicle Heading to local struct.

    gpsUBXDataStruct.magDec = myGNSS.packetUBXNAVPVT->data.magDec;              // Copy the Magnetic Declination to local struct.
    //gpsUBXDataStruct.magDec = ubxDataStruct->magDec;                            // Copy the Magnetic Declination to local struct.

    gpsUBXDataStruct.valid = true;  // This means the data in the Data Struct is valid.

    #if defined (DEBUG_GPSOUTPUTDATA_GPSMODULE_DEBUG)
        if (gpsUBXDataStruct.validTime == true)
            {
                Serial.print(F("\nTime: ")); // Print the time
                if (gpsUBXDataStruct.hour < 10) Serial.print(F("0")); // Print a leading zero if required
                Serial.print(gpsUBXDataStruct.hour);
                Serial.print(F(":"));
                if (gpsUBXDataStruct.min < 10) Serial.print(F("0")); // Print a leading zero if required
                Serial.print(gpsUBXDataStruct.min);
                Serial.print(F(":"));
                if (gpsUBXDataStruct.sec < 10) Serial.print(F("0")); // Print a leading zero if required
                Serial.print(gpsUBXDataStruct.sec);
                Serial.print(F("."));
                if (gpsUBXDataStruct.iTOW < 100) Serial.print(F("0")); // Print the trailing zeros correctly
                if (gpsUBXDataStruct.iTOW < 10) Serial.print(F("0"));
                Serial.print(gpsUBXDataStruct.iTOW);
                Serial.println(F(" UTC or GMT"));
            }
        else
            {
               Serial.println(F("GPS Time is not Valid...")); 
            }
        
        if (gpsUBXDataStruct.validDate == true)
            {
                Serial.print(F("mm/dd/year: ")); // Print the month
                if (gpsUBXDataStruct.month < 10) Serial.print(F("0")); // Print a leading zero if required
                Serial.print(gpsUBXDataStruct.month);
                Serial.print(F("/"));
                if (gpsUBXDataStruct.day < 10) Serial.print(F("0")); // Print a leading zero if required
                Serial.print(gpsUBXDataStruct.day);
                Serial.print(F("/"));
                Serial.println(gpsUBXDataStruct.year);
            }
        else
            {
                Serial.println(F("GPS Date is not Valid..."));
            }

        if (gpsUBXDataStruct.fixType != NO_FIX)
            {
                Serial.print(F("Fix Type: "));
                switch (gpsUBXDataStruct.fixType)
                    {
                        case NO_FIX:
                            Serial.println(F("NO FIX"));  // Print the Heading.
                            break;
                        case DEAD_RECKONING_ONLY:
                            Serial.println(F("DR ONLY"));  // Print the Heading.
                            break;
                        case TWO_D_FIX:
                            Serial.println(F("TWO_D_FIX"));  // Print the Heading.
                            break;
                        case THREE_D_FIX:
                            Serial.println(F("THREE_D_FIX"));  // Print the Heading.
                            break;
                        case GNSS_DR_COMBINED:
                            Serial.println(F("GNSS_DR_COMBINED"));  // Print the Heading.
                            break;
                        case TIME_FIX_ONLY:
                            Serial.println(F("TIME_FIX_ONLY"));  // Print the Heading.
                            break;
                                                        
                        default:
                            Serial.println(F("BAD PACKET"));  // Print the Heading.
                            break;
                    }
                Serial.print(F("Lat: "));
                Serial.println(gpsUBXDataStruct.lat, 6);

                Serial.print(F("Long: "));
                Serial.println( gpsUBXDataStruct.lon, 6);

                Serial.print(F("Altitude above Mean Sea Level: "));
                Serial.print( gpsUBXDataStruct.hMSL, 2);
                Serial.println(F(" Feet"));

                Serial.print(F("Number of Sats Used: "));
                Serial.println(gpsUBXDataStruct.numSV);
                Serial.println(F("\n"));
            }
        else
            {
                Serial.println(F("Fix Type: NO FIX...\n"));  // No fix means there is no valid geoposition data.
            }
        
    #endif
    

    if (coldStart == true)
        {
            coldStart = false;
        }
}


/*******************************************************************************************************************
* These structs are for the Check for Preferences function, Set Day of the Week function, Set Master Preferences function,
* Temp Sensors Preferences function, set Time Zone function, set Rain Preferences function,
* set Time Preferences function, and the Numeric Keypad function.
*
* Round Rectangle definitions:
* char *text, RA8875tsize fontSize, Colors textColor, uint8_t numberOfTextLines, int16_t setBeginningXPosition,
* int16_t setBeginningYPosition, int16_t Width, int16_t Height, int16_t radius, Colors fillColor, Colors borderColor.
*
* Round Rectangle Button definitions:
* Figure_types buttonShape, char *text, int16_t setBeginningXPosition, int16_t setBeginningYPosition, int16_t Width,
* int16_t Height, int16_t radius, RA8875tsize fontSize, uint8_t numberOfTextLines, Colors textColor, Colors fillColor,
* Colors borderColor.
*******************************************************************************************************************/

/*####################################################################################################*/
/// These next 6 Buttons (2 rows and 3 columns) definitions are for the Set Master Preferences function.
/*####################################################################################################*/
// Create a Round Rectangle Button struct for the SetTimePreferences.
SelectableShapeButton SetTimePreferences( RNDRECTANGLE, (char*)"Set Time Preferences", SixButtonPanel1st_XPosition, SixButtonPanel1st_YPosition, SixButtonPanel_Width, SixButtonPanel_Height, SixButtonPanel_radius, SixButtonPanel_radius, 2, true, 3, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the SetRainPreferences.
SelectableShapeButton SetRainPreferences( RNDRECTANGLE, (char*)"Set Rain Preferences", SixButtonPanel2nd_XPosition, SixButtonPanel2nd_YPosition, SixButtonPanel_Width, SixButtonPanel_Height, SixButtonPanel_radius, SixButtonPanel_radius, 2, true, 3, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the SetTempSensorsPreferences.
SelectableShapeButton SetTempSensorsPreferences( RNDRECTANGLE, (char*)"Set Temp-Sens Prefs", SixButtonPanel3rd_XPosition, SixButtonPanel3rd_YPosition, SixButtonPanel_Width, SixButtonPanel_Height, SixButtonPanel_radius, SixButtonPanel_radius, 2, true, 3, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Not Used.
SelectableShapeButton TFTSettings( RNDRECTANGLE, (char*)"TFT Settings", SixButtonPanel4th_XPosition, SixButtonPanel4th_YPosition, SixButtonPanel_Width, SixButtonPanel_Height, SixButtonPanel_radius, SixButtonPanel_radius, 2, true, 2, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Reset Master Function.
SelectableShapeButton ResetMaster( RNDRECTANGLE, (char*)"Reset Master", SixButtonPanel5th_XPosition, SixButtonPanel5th_YPosition, SixButtonPanel_Width, SixButtonPanel_Height, SixButtonPanel_radius, SixButtonPanel_radius, 2, true, 2, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Reset Slave Function.
SelectableShapeButton ResetSlave( RNDRECTANGLE, (char*)"Reset Slave", SixButtonPanel6th_XPosition, SixButtonPanel6th_YPosition, SixButtonPanel_Width, SixButtonPanel_Height, SixButtonPanel_radius, SixButtonPanel_radius, 2, true, 2, MAGENTA, WHITE, BLUE );


/*####################################################################################################*/
/// These next 7 Buttons (2 rows and 4 columns) definitions are for the Set Day of the Week function.
/*####################################################################################################*/
// Create a Round Rectangle Button struct for the Sunday.
SelectableShapeButton Sunday( RNDRECTANGLE, (char*)"Sunday", EightButtonPanel1st_XPosition, EightButtonPanel1st_YPosition, EightButtonPanel_Width, EightButtonPanel_Height, EightButtonPanel_radius, EightButtonPanel_radius, 2, true, 1, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Monday.
SelectableShapeButton Monday( RNDRECTANGLE, (char*)"Monday", EightButtonPanel2nd_XPosition, EightButtonPanel2nd_YPosition, EightButtonPanel_Width, EightButtonPanel_Height, SixButtonPanel_radius, EightButtonPanel_radius, 2, true, 1, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Tuesday.
SelectableShapeButton Tuesday( RNDRECTANGLE, (char*)"Tuesday", EightButtonPanel3rd_XPosition, EightButtonPanel3rd_YPosition, EightButtonPanel_Width, EightButtonPanel_Height, EightButtonPanel_radius, EightButtonPanel_radius, 2, true, 1, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Wednesday.
SelectableShapeButton Wednesday( RNDRECTANGLE, (char*)"Wednesday", EightButtonPanel4th_XPosition, EightButtonPanel4th_YPosition, EightButtonPanel_Width, EightButtonPanel_Height, EightButtonPanel_radius, EightButtonPanel_radius, 2, true, 1, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Thursday.
SelectableShapeButton Thursday( RNDRECTANGLE, (char*)"Thursday", EightButtonPanel5th_XPosition, EightButtonPanel5th_YPosition, EightButtonPanel_Width, EightButtonPanel_Height, EightButtonPanel_radius, EightButtonPanel_radius, 2, true, 1, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Friday.
SelectableShapeButton Friday( RNDRECTANGLE, (char*)"Friday", EightButtonPanel6th_XPosition, EightButtonPanel6th_YPosition, EightButtonPanel_Width, EightButtonPanel_Height, EightButtonPanel_radius, EightButtonPanel_radius, 2, true, 1, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Saturday.
SelectableShapeButton Saturday( RNDRECTANGLE, (char*)"Saturday", EightButtonPanel7th_XPosition, EightButtonPanel7th_YPosition, EightButtonPanel_Width, EightButtonPanel_Height, EightButtonPanel_radius, EightButtonPanel_radius, 2, true, 1, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the NotUsed.
//SelectableShapeButton NotUsed2( RNDRECTANGLE, (char*)"Not Used", EightButtonPanel8th_XPosition, EightButtonPanel8th_YPosition, EightButtonPanel_Width, EightButtonPanel_Height, EightButtonPanel_radius, EightButtonPanel_radius, 2, true, 2, MAGENTA, WHITE, BLUE );


/*####################################################################################################*/
/// These next 12 Buttons definitions are for the set Time Zone function.
/*####################################################################################################*/
// Create a Round Rectangle Button struct for the HawaiiTimeZone.
SelectableShapeButton HawaiiTimeZone( RNDRECTANGLE, (char*)"Hawaii Time Zone", TwelveBtPnl1st_XPosition, TwelveBtPnl1st_YPosition, TwelveBtPnl_Width, TwelveBtPnl_Height, TwelveBtPnl_radius, TwelveBtPnl_radius, 1, true, 3, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the PacificTimeZone.
SelectableShapeButton PacificTimeZone( RNDRECTANGLE, (char*)"Pacific Time Zone", TwelveBtPnl2nd_XPosition, TwelveBtPnl2nd_YPosition, TwelveBtPnl_Width, TwelveBtPnl_Height, TwelveBtPnl_radius, TwelveBtPnl_radius, 1, true, 3, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the MountainTimeZone.
SelectableShapeButton MountainTimeZone( RNDRECTANGLE, (char*)"Mountain Time Zone", TwelveBtPnl3rd_XPosition, TwelveBtPnl3rd_YPosition, TwelveBtPnl_Width, TwelveBtPnl_Height, TwelveBtPnl_radius, TwelveBtPnl_radius, 1, true, 3, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the CentralTimeZone.
SelectableShapeButton CentralTimeZone( RNDRECTANGLE, (char*)"Central Time Zone", TwelveBtPnl4th_XPosition, TwelveBtPnl4th_YPosition, TwelveBtPnl_Width, TwelveBtPnl_Height, TwelveBtPnl_radius, TwelveBtPnl_radius, 1, true, 3, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the EasternTimeZone.
SelectableShapeButton EasternTimeZone( RNDRECTANGLE, (char*)"Eastern Time Zone", TwelveBtPnl5th_XPosition, TwelveBtPnl5th_YPosition, TwelveBtPnl_Width, TwelveBtPnl_Height, TwelveBtPnl_radius, TwelveBtPnl_radius, 1, true, 3, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Puerto Rico and US Virgin Islands TimeZone.
SelectableShapeButton PuertoRicoUSVirginIslandsTimeZone( RNDRECTANGLE, (char*)"Puerto Rico TmZone", TwelveBtPnl6th_XPosition, TwelveBtPnl6th_YPosition, TwelveBtPnl_Width, TwelveBtPnl_Height, TwelveBtPnl_radius, TwelveBtPnl_radius, 1, true, 3, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Argentina Time Zone.
SelectableShapeButton ArgentinaTimeZone( RNDRECTANGLE, (char*)"Argentina TimeZone", TwelveBtPnl7th_XPosition, TwelveBtPnl7th_YPosition, TwelveBtPnl_Width, TwelveBtPnl_Height, TwelveBtPnl_radius, TwelveBtPnl_radius, 1, true, 3, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Time Zone.
SelectableShapeButton LondonTimeZone( RNDRECTANGLE, (char*)"London Time Zone", TwelveBtPnl8th_XPosition, TwelveBtPnl8th_YPosition, TwelveBtPnl_Width, TwelveBtPnl_Height, TwelveBtPnl_radius, TwelveBtPnl_radius, 1, true, 3, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the TimeZone.
SelectableShapeButton CentralEuTimeZone( RNDRECTANGLE, (char*)"Central EU TimeZone", TwelveBtPnl9th_XPosition, TwelveBtPnl9th_YPosition, TwelveBtPnl_Width, TwelveBtPnl_Height, TwelveBtPnl_radius, TwelveBtPnl_radius, 1, true, 3, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the LondonTimeZone.
SelectableShapeButton EasternEuTimeZone( RNDRECTANGLE, (char*)"Eastern EU TimeZone", TwelveBtPnl10th_XPosition, TwelveBtPnl10th_YPosition, TwelveBtPnl_Width, TwelveBtPnl_Height, TwelveBtPnl_radius, TwelveBtPnl_radius, 1, true, 3, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button  structfor the Central European Time Zone.
SelectableShapeButton IndiaTimeZone( RNDRECTANGLE, (char*)"India TimeZone", TwelveBtPnl11th_XPosition, TwelveBtPnl11th_YPosition, TwelveBtPnl_Width, TwelveBtPnl_Height, TwelveBtPnl_radius, TwelveBtPnl_radius, 1, true, 2, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Eastern European Time Zone.
SelectableShapeButton AustraliaEasternTimeZone( RNDRECTANGLE, (char*)"Australia Eastern TimeZone", TwelveBtPnl12th_XPosition, TwelveBtPnl12th_YPosition, TwelveBtPnl_Width, TwelveBtPnl_Height, TwelveBtPnl_radius, TwelveBtPnl_radius, 1, true, 3, MAGENTA, WHITE, BLUE );


/*####################################################################################################*/
/// These next 4 Buttons definitions are for the set Time Preferences function.
/*####################################################################################################*/
// Create a Round Rectangle Button struct for the SetTimeZone.
SelectableShapeButton SetTimeZone( RNDRECTANGLE, (char*)"Set Time Zone", FourButtonPanel1st_XPosition, FourButtonPanel1st_YPosition, FourButtonPanel_Width, FourButtonPanel_Height, FourButtonPanel_radius, FourButtonPanel_radius, 1, true, 3, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the NotUsed.
SelectableShapeButton SetWeekday( RNDRECTANGLE, (char*)"Set Weekday", FourButtonPanel2nd_XPosition, FourButtonPanel2nd_YPosition, FourButtonPanel_Width, FourButtonPanel_Height, FourButtonPanel_radius, FourButtonPanel_radius, 1, true, 2, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the NotUsed.
SelectableShapeButton SetTimeFromGPS( RNDRECTANGLE, (char*)"Set Time from GPS", FourButtonPanel3rd_XPosition, FourButtonPanel3rd_YPosition, FourButtonPanel_Width, FourButtonPanel_Height, FourButtonPanel_radius, FourButtonPanel_radius, 1, true, 4, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct  structfor the NotUsed.
SelectableShapeButton SetDayliteSavings( RNDRECTANGLE, (char*)"Set Daylite Savings", FourButtonPanel4th_XPosition, FourButtonPanel4th_YPosition, FourButtonPanel_Width, FourButtonPanel_Height, FourButtonPanel_radius, FourButtonPanel_radius, 1, true, 4, MAGENTA, WHITE, BLUE );


/*####################################################################################################*/
/// These next 4 Buttons definitions are for the set TFT Screen Preferences function.
/*####################################################################################################*/
// Create a Round Rectangle Button struct for the Set Dimming Time for the TFT.
SelectableShapeButton SetDimTime( RNDRECTANGLE, (char*)"Set Dim Time", FourButtonPanel1st_XPosition, FourButtonPanel1st_YPosition, FourButtonPanel_Width, FourButtonPanel_Height, FourButtonPanel_radius, FourButtonPanel_radius, 1, true, 3, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Set Wakeup Time for the TFT.
SelectableShapeButton SetWakeupTime( RNDRECTANGLE, (char*)"Set Wakeup Time", FourButtonPanel2nd_XPosition, FourButtonPanel2nd_YPosition, FourButtonPanel_Width, FourButtonPanel_Height, FourButtonPanel_radius, FourButtonPanel_radius, 1, true, 3, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Set Day Time Brightness for the TFT.
SelectableShapeButton SetDaytimeBrightness( RNDRECTANGLE, (char*)"Set Daytime Brightness", FourButtonPanel3rd_XPosition, FourButtonPanel3rd_YPosition, FourButtonPanel_Width, FourButtonPanel_Height, FourButtonPanel_radius, FourButtonPanel_radius, 1, true, 3, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Set Night Time Brightness for the TFT.
SelectableShapeButton SetNightimeBrightness( RNDRECTANGLE, (char*)"Set Nightime Brightness", FourButtonPanel4th_XPosition, FourButtonPanel4th_YPosition, FourButtonPanel_Width, FourButtonPanel_Height, FourButtonPanel_radius, FourButtonPanel_radius, 1, true, 3, MAGENTA, WHITE, BLUE );

short dayTimeScreenBrightness = 255;
short nightTimeScreenBrightness = 20;

/*####################################################################################################*/
/// These next 15 Buttons (4 rows and 4 columns), plus Message definitions are for the Numeric Keypad function.
///  __________________
///  | 8 | 9 | - | C |
///   ------------------
///  | 4 | 5 | 6 | 7 |
///   ------------------
///  | 0 | 1 | 2 | 3 |
///   ------------------
///  | Enter  |  .   |
///   ------------------
/*####################################################################################################*/

// Create a Round Rectangle Shape struct with no button for the Message to user.
RndRectangle ButtonMessage( (char*)"                  ", 1, true, MAGENTA, (uint8_t)0, NumericKeypadMessage_XPosition, NumericKeypadMessage_YPosition, NumericKeypadMessage_Width, NumericKeypadMessage_Height, NumericKeypadMessage_radius, NumericKeypadMessage_radius, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Eight Button.
SelectableShapeButton Button8( RNDRECTANGLE, (char*)"8", NumericKeypad1st_XPosition, NumericKeypad1st_YPosition, NumericKeypad_Width, NumericKeypad_Height, NumericKeypad_radius, NumericKeypadMessage_radius, 1, true, 1, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Nine Button.
SelectableShapeButton Button9( RNDRECTANGLE, (char*)"9", NumericKeypad2nd_XPosition, NumericKeypad2nd_YPosition, NumericKeypad_Width, NumericKeypad_Height, NumericKeypad_radius, NumericKeypadMessage_radius, 1, true, 1, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Minus Sign.
SelectableShapeButton ButtonMinusSign( RNDRECTANGLE, (char*)"Chng Sign", NumericKeypad3rd_XPosition, NumericKeypad3rd_YPosition, NumericKeypad_Width, NumericKeypad_Height, NumericKeypad_radius, NumericKeypadMessage_radius, 1, true, 2, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Clear Button.
SelectableShapeButton ButtonC( RNDRECTANGLE, (char*)"Clear", NumericKeypad4th_XPosition, NumericKeypad4th_YPosition, NumericKeypad_Width, NumericKeypad_Height, NumericKeypad_radius, NumericKeypadMessage_radius, 1, true, 1, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Four Button.
SelectableShapeButton Button4( RNDRECTANGLE, (char*)"4", NumericKeypad5th_XPosition, NumericKeypad5th_YPosition, NumericKeypad_Width, NumericKeypad_Height, NumericKeypad_radius, NumericKeypadMessage_radius, 1, true, 1, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Five Button.
SelectableShapeButton Button5( RNDRECTANGLE, (char*)"5", NumericKeypad6th_XPosition, NumericKeypad6th_YPosition, NumericKeypad_Width, NumericKeypad_Height, NumericKeypad_radius, NumericKeypadMessage_radius, 1, true, 1, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Six Button.
SelectableShapeButton Button6( RNDRECTANGLE, (char*)"6", NumericKeypad7th_XPosition, NumericKeypad7th_YPosition, NumericKeypad_Width, NumericKeypad_Height, NumericKeypad_radius, NumericKeypadMessage_radius, 1, true, 1, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Seven Button.
SelectableShapeButton Button7( RNDRECTANGLE, (char*)"7", NumericKeypad8th_XPosition, NumericKeypad8th_YPosition, NumericKeypad_Width, NumericKeypad_Height, NumericKeypad_radius, NumericKeypadMessage_radius, 1, true, 1, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Zero Button.
SelectableShapeButton Button0( RNDRECTANGLE, (char*)"0", NumericKeypad9th_XPosition, NumericKeypad9th_YPosition, NumericKeypad_Width, NumericKeypad_Height, NumericKeypad_radius, NumericKeypadMessage_radius, 1, true, 1, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the One Button.
SelectableShapeButton Button1( RNDRECTANGLE, (char*)"1", NumericKeypad10th_XPosition, NumericKeypad10th_YPosition, NumericKeypad_Width, NumericKeypad_Height, NumericKeypad_radius, NumericKeypadMessage_radius, 1, true, 1, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Two Button.
SelectableShapeButton Button2( RNDRECTANGLE, (char*)"2", NumericKeypad11th_XPosition, NumericKeypad11th_YPosition, NumericKeypad_Width, NumericKeypad_Height, NumericKeypad_radius, NumericKeypadMessage_radius, 1, true, 1, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct struct for the Three Button.
SelectableShapeButton Button3( RNDRECTANGLE, (char*)"3", NumericKeypad12th_XPosition, NumericKeypad12th_YPosition, NumericKeypad_Width, NumericKeypad_Height, NumericKeypad_radius, NumericKeypadMessage_radius, 1, true, 1, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the Enter Key.
SelectableShapeButton ButtonEnter( RNDRECTANGLE, (char*)"Enter", NumericKeypad13th_XPosition, NumericKeypad13th_YPosition, NumericKeypad13th_Width, NumericKeypad13th_Height, NumericKeypad_radius, NumericKeypadMessage_radius, 1, true, 1, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct for the (.) decimal point Key.
SelectableShapeButton ButtonDecimalPoint( RNDRECTANGLE, (char*)".", NumericKeypad14th_XPosition, NumericKeypad14th_YPosition, NumericKeypad_Width, NumericKeypad_Height, NumericKeypad_radius, NumericKeypadMessage_radius, 1, true, 1, MAGENTA, WHITE, BLUE );

// Create a Round Rectangle Button struct with no button for the Answer.
RndRectangle ButtonAnswer( (char*)"          ", 1, true, MAGENTA, 0, NumericKeypadAnswer_XPosition, NumericKeypadAnswer_YPosition, NumericKeypadAnswer_Width, NumericKeypadAnswer_Height, NumericKeypadAnswer_radius, NumericKeypadMessage_radius, WHITE, BLUE );

float numberEnteredFromKeypad = 0;  // This is the number returned from the numeric keypad functions.


/*******************************************************************************************************************
* These definitions are for the FLIR Lepton functions.
*******************************************************************************************************************/
#if defined(USINGFLIRLEPTON)
    //Array to store one Lepton frame
    volatile byte leptonFrame[164];

    //Array to store 80 x 60 RAW14 pixels
    uint16_t rawValues[4800];
    uint16_t normalized_rawValues[4800];

    //Define the CS port for your FLIR Lepton here
    #define Lepton_CS 38  // SPI1.

    //Define the SPI pins for the FLIR Lepton Sensor here, Teensy 4.1 has 2 SPI ports.
    #define FLIR_sclk 27
    #define FLIR_miso 39
    #define FLIR_mosi 26

#endif


/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/******************************************  Define Functions that will be used. **********************************************************/
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/



/*******************************************************************************************************************
* Start Lepton SPI Transmission
*******************************************************************************************************************/
#if defined(USINGFLIRLEPTON)
    void beginLeptonSPI()
        {
            //Begin SPI Transaction on alternative Clock
            SPI1.beginTransaction(SPISettings(20000000, MSBFIRST, SPI_MODE0));
            //Start transfer  - CS LOW
            digitalWriteFast(Lepton_CS, LOW);

        }
#endif


/*******************************************************************************************************************
* End Lepton SPI Transmission
*******************************************************************************************************************/
#if defined(USINGFLIRLEPTON)
    void endLeptonSPI()
        {
            //End transfer - CS HIGH
            digitalWriteFast(Lepton_CS, HIGH);
            //End SPI Transaction
            SPI1.endTransaction();
        }
#endif


/*******************************************************************************************************************
* Print out the 80 x 60 raw values array for every complete image
*******************************************************************************************************************/
#if defined(USINGFLIRLEPTON)
    void printValues()
        {
            for(int i=0; i<60; i++)
                {
                    for(int j=0; j<80; j++)
                        {
                            Serial.print(rawValues[(i*80) + j]);
                            Serial.print(" ");
                            //tft.drawPixel(i, j, 7000);
                        }
                    Serial.println();
                }
        }
#endif


/*******************************************************************************************************************
* Reads one line (164 Bytes) from the lepton over SPI
* TODO: Fix this spi transfer issue, get full frame of 164 bytes.
*******************************************************************************************************************/
    #if defined(USINGFLIRLEPTON)
        boolean leptonReadFrame(uint8_t line)
            {
                byte dataByte;
                bool success = true;
                //Receive one frame over SPI
                //SPI1.transfer(leptonFrame);
                SPI1.transfer(dataByte);
                //Check for success
                if ((leptonFrame[0] & 0x0F) == 0x0F)
                    {
                        success = false;
                    }
                else if (leptonFrame[1] != line)
                    {
                        success = false;
                    }
                    
                return success;
            }
    #endif


/*******************************************************************************************************************
* Get one image from the Lepton module
*******************************************************************************************************************/
    #if defined(USINGFLIRLEPTON)
        void getTemperatures()
            {
                byte leptonError = 0;
                byte line;

                //int color;
                
                //Begin SPI Transmission
                beginLeptonSPI();
                do
                    {
                        leptonError = 0;
                        for (line = 0; line < 60; line++)
                            {
                                //Reset if the expected line does not match the answer
                                if (!leptonReadFrame(line))
                                    {
                                        //Reset line to -1, will be zero in the next cycle
                                        line = -1;
                                        //Raise Error count
                                        leptonError++;
                                        //Little delay
                                        delay(1);
                                        //If the Error count is too high, reset the device
                                        if (leptonError > 100)
                                            {
                                                //Re-Sync the Lepton
                                                endLeptonSPI();
                                                delay(186);
                                                beginLeptonSPI();
                                                break;
                                            }
                                    }
                                //If line matches answer, save the packet
                                else
                                    {
                                        //Go through the video pixels for one video line
                                        for (int column = 0; column < 80; column++)
                                            {
                                                uint16_t result = (uint16_t)(leptonFrame[2 * column + 4] << 8
                                                    | leptonFrame[2 * column + 5]);
                                                //Save to array
                                                rawValues[column + (line * 80)] = result;
                                            }
                                    }
                            }
                        //} while ((leptonError > 100) || (line != 60));
                    }
                while ((line != 60));
                //End Lepton SPI
                endLeptonSPI();
            }
    #endif


/*******************************************************************************************************************
* This Function blanks out a rectangle shaped box on the TFT monitor, which effectivly blanks out section of the display.
*
* Needs:
*   xPos:       Starting X Position.
*   yPos:       Starting Y Position.
*   Width:      Width of the blanking rectangle.
*   Height:     Height of the blanking rectangle.  
* Returns:
*   Nothing.
*******************************************************************************************************************/
void clearTFTSensorData(uint16_t xPos, uint16_t yPos, uint16_t Width, uint16_t Height)
    {
        tft.fillRect(xPos, yPos, Width, Height, BLACK);
    }


void clearStatusLine(void)
    {
        clearTFTSensorData(XLEFT, YBOTTOM - ( Ysize ), (X_CONST - 1), ( Ysize ) );
    }


/*********************************************************************************************************************
*   This is the Restart GPS/GNSS subroutine.  It does a warm or cold restart depending on the state of warmStart BOOL
*   Setup the GNSS (GPS) to work on Serial port.
*   
*   Assume that the U-Blox GNSS is running at 9600 baud (the default) up to 230400 baud.
*   Initialize the Serial port
*   bool SFE_UBLOX_GNSS::begin(Stream &serialPort, uint16_t maxWait, bool assumeSuccess)
*   Loop until we're in sync and then ensure it's at 19200 baud.
*
*   Needs:
*       Bool warmStart:  If true do a warm start, if false do a cold start.
*       Bool verboseDisplay:  If true restart GPS_GNSS will display its individual output status.
*   Returns:
*       Nothing
**********************************************************************************************************************/
void restartGPS_GNSS(bool warmstart, bool verboseDisplay)
    {
        uint32_t debug_start;
        // Uncomment one of these 3 lines to enable helpful debug messages on Serial or SerialUSB:
        #if defined(DEBUG_GPSOUTPUTDATA_GPSMODULE_DEBUG)
            //myGNSS.enableDebugging(); //Enable all the debug messages over Serial (default)
            //myGNSS.enableDebugging(Serial, true); //Enable only the critical debug messages over Serial.

            #if defined(DEBUG_GPSOUTPUT_LIMITEDDATAOUTPUT_GPSMODULE)
                myGNSS.enableDebugging(SerialUSB, true); //Enable debug messages over Serial USB
            #endif

            #if defined(DEBUG_GPSOUTPUT_FULLDEBUGOUTPUT_GPSMODULE)
                myGNSS.enableDebugging(SerialUSB, false); //Enable debug messages over Serial USB
            #endif

        #endif

        if (verboseDisplay == true)
            {
                Serial.println(F("Setting up the GPS/GNSS to work on Serial port 7..."));
                Serial.println(F("- Trying to find GPS/GNSS Module for 5 seconds, otherwise No GPS is Available...\n"));
                #if defined(STATUS_LINE_OUTPUT)
                    clearStatusLine(); // Clear any leftovers in the status line.
                    tft.printStatusLine(0, myColors[1], myColors[0], "Setting up the GPS/GNSS to work on Serial port 7...");
                    delay(StatuslineDisplayTime);
                #endif
            }

        bool SetDisableNMEAMessageComplete = false;
        bool UARTOneOutputComplete = false;
        bool SetNavFreqComplete = false;
        bool SetAutoPvtComplete = false;
        bool getTimePulseParameters = false;
        bool SetAutoPVTCallbackPtrComplete = false;
        GPS_GNSS_Present = false;

        if (warmstart == true)
            {
                wdt.feed();  // Kick the dog every 10 seconds, its set to reset the teensy in 15 seconds.
                myGNSS.factoryReset();
                myGNSS.end();  // This clears and frees any buffers allocated in .begin.
                coldStart = false;
                GPS_GNSS_Present = false;  // GPS is not present.
            }
        else
            {
                coldStart = true; 
            }

        debug_start = millis();

        do
            {

                /***********************************************************************************/
                /************************** Try connecting at 9600 baud.****************************/
                /***********************************************************************************/

                if (verboseDisplay == true)
                    {
                        Serial.println(F("- GPS/GNSS: Trying 9600 baud..."));
                        #if defined(STATUS_LINE_OUTPUT)
                            clearStatusLine();  // Clear any leftovers in the status line.
                            tft.printStatusLine(0,myColors[1],myColors[0],"- GPS/GNSS: trying 9600 baud...");
                            delay(StatuslineDisplayTime);
                        #endif 
                    }

                GPSHWSERIAL.begin(9600ul);
                myGNSS.setFileBufferSize(SERIAL7_RX_BUFFER_SIZE); // Set the File Buffer size to SERIAL7_RX_BUFFER_SIZE, this must be done before .begin.

                if (verboseDisplay == true)
                    {
                        Serial.print(F("- The file buffer size is: "));
                        Serial.println(myGNSS.getFileBufferSize());
                    }

                if (myGNSS.begin(GPSHWSERIAL) == true)
                    {  // Success! Connected at 9600 baud
                        if (GPS_GNSS_Speed == 9600ul)
                            {
                                if (verboseDisplay == true)
                                    {
                                        Serial.println("- GPS/GNSS: Already connected at the requested speed (9600), no need to change to new baud rate");
                                        #if defined(STATUS_LINE_OUTPUT)
                                            clearStatusLine();  // Clear any leftovers in the status line.
                                            tft.printStatusLine(0,myColors[1],myColors[0],"GPS/GNSS: Connected at 9600 baud, switching to 19200...");
                                            delay(StatuslineDisplayTime);
                                        #endif
                                    }
                            }
                        else
                            {
                                if (verboseDisplay == true)
                                    {
                                        Serial.printf("- GPS/GNSS: Connected at 9600 baud, switching to new %u baud...\n", GPS_GNSS_Speed);
                                        #if defined(STATUS_LINE_OUTPUT)
                                            clearStatusLine();  // Clear any leftovers in the status line.
                                            tft.printStatusLine(0,myColors[1],myColors[0],"GPS/GNSS: Connected at 9600 baud, switching to 19200...");
                                            delay(StatuslineDisplayTime);
                                        #endif
                                    }
                                myGNSS.setSerialRate(GPS_GNSS_Speed); // Now the GPS is communicating at the new speed.
                                GPSHWSERIAL.end();                    // Serial 7 end at 9600 baud.
                                GPSHWSERIAL.begin(GPS_GNSS_Speed);    // Serial 7 begin at new speed.
                            }
                        
                        GPS_GNSS_Present = true;  // GPS is present.
                        break;  // Break out of the do loop.
                    }

                GPS_GNSS_Present = false;  // No GPS is present.

                if (verboseDisplay == true)
                    {
                        Serial.println(F("- GPS/GNSS 9600 baud connection failed...\n"));
                        #if defined(STATUS_LINE_OUTPUT)
                            clearStatusLine();  // Clear any leftovers in the status line.
                            tft.printStatusLine(0,myColors[1],myColors[0],"- GPS/GNSS 9600 baud didn't work lets wait .05 seconds and try again...");
                            delay(StatuslineDisplayTime);
                        #endif
                    }

                myGNSS.end();  // This clears and frees any buffers allocated in .begin.
                GPSHWSERIAL.end();  // Serial 7 end at 9600 baud.

                /***********************************************************************************/
                /************************** Try connecting at 19200 baud.***************************/
                /***********************************************************************************/

                if (verboseDisplay == true)
                    {
                        Serial.println(F("- GPS/GNSS: Trying 19200 baud..."));
                        #if defined(STATUS_LINE_OUTPUT)
                            clearStatusLine();  // Clear any leftovers in the status line.
                            tft.printStatusLine(0,myColors[1],myColors[0],"- GPS/GNSS: trying 19200 baud...");
                            delay(StatuslineDisplayTime);
                        #endif 
                    }

                GPSHWSERIAL.begin(19200ul);
                myGNSS.setFileBufferSize(SERIAL7_RX_BUFFER_SIZE); // Set the File Buffer size to SERIAL7_RX_BUFFER_SIZE, this must be done before .begin.

                if (verboseDisplay == true)
                    {
                        Serial.print(F("- The file buffer size is: "));
                        Serial.println(myGNSS.getFileBufferSize());
                    }

                if (myGNSS.begin(GPSHWSERIAL) == true)
                    {  // Success! Connected at 19200
                        if (GPS_GNSS_Speed == 19200ul)
                            {
                                if (verboseDisplay == true)
                                    {
                                        Serial.println("- GPS/GNSS: Already connected at the requested speed (19200), no need to change to new baud rate...");
                                        #if defined(STATUS_LINE_OUTPUT)
                                            clearStatusLine();  // Clear any leftovers in the status line.
                                            tft.printStatusLine(0,myColors[1],myColors[0],"GPS/GNSS: Connected at 19200 baud...");
                                            delay(StatuslineDisplayTime);
                                        #endif
                                    }
                            }
                        else
                            {
                                if (verboseDisplay == true)
                                    {
                                        Serial.printf("- GPS/GNSS: Connected at 19200 baud, switching to %u baud...\n", GPS_GNSS_Speed);
                                        #if defined(STATUS_LINE_OUTPUT)
                                            clearStatusLine();  // Clear any leftovers in the status line.
                                            tft.printStatusLine(0,myColors[1],myColors[0],"GPS/GNSS: Connected at 19200 baud...");
                                            delay(StatuslineDisplayTime);
                                        #endif
                                    }
                                myGNSS.setSerialRate(GPS_GNSS_Speed); // Now the GPS is communicating at the new speed.
                                GPSHWSERIAL.end();                    // Serial 7 end at 19200 baud.
                                GPSHWSERIAL.begin(GPS_GNSS_Speed);    // Serial 7 begin at new speed.
                            }
                        
                        GPS_GNSS_Present = true;  // GPS is present.
                        break;  // Break out of the do loop.
                    }

                if (verboseDisplay == true)
                    {
                        Serial.println(F("- GPS/GNSS 19200 baud connection failed...\n"));
                        #if defined(STATUS_LINE_OUTPUT)
                            clearStatusLine();  // Clear any leftovers in the status line.
                            tft.printStatusLine(0,myColors[1],myColors[0],"- GPS/GNSS 19200 baud connection failed...");
                            delay(StatuslineDisplayTime);
                        #endif 
                    }

                GPS_GNSS_Present = false;  // No GPS is present.

                myGNSS.end();  // This clears and frees any buffers allocated in .begin.
                GPSHWSERIAL.end();  // Serial 7 end at 19200 baud.

                wdt.feed(); // Kick the dog, its set to reset the teensy in 12 seconds.

                /***********************************************************************************/
                /************************** Try connecting at 38400 baud.***************************/
                /***********************************************************************************/

                if (verboseDisplay == true)
                    {
                        Serial.println(F("- GPS/GNSS: Trying 38400 baud..."));
                        #if defined(STATUS_LINE_OUTPUT)
                            clearStatusLine();  // Clear any leftovers in the status line.
                            tft.printStatusLine(0,myColors[1],myColors[0],"- GPS/GNSS: trying 38400 baud...");
                            delay(StatuslineDisplayTime);
                        #endif
                    }
                    
                GPSHWSERIAL.begin(38400ul);
                myGNSS.setFileBufferSize(SERIAL7_RX_BUFFER_SIZE); // Set the File Buffer size to SERIAL7_RX_BUFFER_SIZE, this must be done before .begin.

                if (verboseDisplay == true)
                    {
                        Serial.print(F("- The file buffer size is: "));
                        Serial.println(myGNSS.getFileBufferSize());
                    }

                if (myGNSS.begin(GPSHWSERIAL) == true)
                    {
                        if (GPS_GNSS_Speed == 38400ul)
                            {
                                if (verboseDisplay == true)
                                    {
                                        Serial.println("- GPS/GNSS: Already connected at the requested speed (38400), no need to change to new baud rate...");
                                        #if defined(STATUS_LINE_OUTPUT)
                                            clearStatusLine();  // Clear any leftovers in the status line.
                                            tft.printStatusLine(0,myColors[1],myColors[0],"GPS/GNSS: Connected at 38400 baud, switching to 19200...");
                                            delay(StatuslineDisplayTime);
                                        #endif
                                    }
                            }
                        else
                            {
                                if (verboseDisplay == true)
                                    {
                                        Serial.printf("- GPS/GNSS: Connected at 38400 baud, switching to %u baud...\n", GPS_GNSS_Speed);
                                        #if defined(STATUS_LINE_OUTPUT)
                                            clearStatusLine();  // Clear any leftovers in the status line.
                                            tft.printStatusLine(0,myColors[1],myColors[0],"GPS/GNSS: Connected at 38400 baud, switching to 19200...");
                                            delay(StatuslineDisplayTime);
                                        #endif
                                    }
                                myGNSS.setSerialRate(GPS_GNSS_Speed); // Now the GPS is communicating at the new speed.
                                GPSHWSERIAL.end();                    // Serial 7 end at 38400 baud.
                                GPSHWSERIAL.begin(GPS_GNSS_Speed);    // Serial 7 begin at new speed.
                            }
                            
                        GPS_GNSS_Present = true;  // GPS is present.
                        break;  // Break out of the do loop.
                    }

                if (verboseDisplay == true)
                    {
                        Serial.println(F("- GPS/GNSS 38400 baud connection failed...\n"));
                    #if defined(STATUS_LINE_OUTPUT)
                        clearStatusLine();  // Clear any leftovers in the status line.
                        tft.printStatusLine(0,myColors[1],myColors[0],"- GPS/GNSS 38400 baud connection failed...");
                        delay(StatuslineDisplayTime);
                    #endif 
                    }

                GPS_GNSS_Present = false;  // No GPS is present.

                myGNSS.end();  // This clears and frees any buffers allocated in .begin.
                GPSHWSERIAL.end();  // Serial 7 end at 38400 baud.
                //delay(10);


                /***********************************************************************************/
                /************************** Try connecting at 57600 baud.***************************/
                /***********************************************************************************/

                if (verboseDisplay == true)
                    {
                        Serial.println(F("- GPS/GNSS: Trying 57600 baud..."));
                        #if defined(STATUS_LINE_OUTPUT)
                            clearStatusLine();  // Clear any leftovers in the status line.
                            tft.printStatusLine(0,myColors[1],myColors[0],"- GPS/GNSS: trying 57600 baud...");
                            delay(StatuslineDisplayTime);
                        #endif
                    }

                GPSHWSERIAL.begin(57600ul);
                myGNSS.setFileBufferSize(SERIAL7_RX_BUFFER_SIZE); // Set the File Buffer size to SERIAL7_RX_BUFFER_SIZE, this must be done before .begin.

                if (verboseDisplay == true)
                    {
                        Serial.print(F("- The file buffer size is: "));
                        Serial.println(myGNSS.getFileBufferSize());
                    }

                if (myGNSS.begin(GPSHWSERIAL) == true)
                    {  // Success! Connected at 57600 baud.
                        if (GPS_GNSS_Speed == 57600ul)
                            {
                                if (verboseDisplay == true)
                                    {
                                        Serial.println("- GPS/GNSS: Already connected at requested speed (57600), no need to change to new baud rate...");
                                        #if defined(STATUS_LINE_OUTPUT)
                                            clearStatusLine();  // Clear any leftovers in the status line.
                                            tft.printStatusLine(0,myColors[1],myColors[0],"GPS/GNSS: Connected at 57600 baud, switching to 19200...");
                                            delay(StatuslineDisplayTime);
                                        #endif
                                    }
                            }
                        else
                            {
                                if (verboseDisplay == true)
                                    {
                                        Serial.printf("- GPS/GNSS: Connected at 57600 baud, switching to %u baud...\n", GPS_GNSS_Speed);
                                        #if defined(STATUS_LINE_OUTPUT)
                                            clearStatusLine();  // Clear any leftovers in the status line.
                                            tft.printStatusLine(0,myColors[1],myColors[0],"GPS/GNSS: Connected at 57600 baud, switching to 19200...");
                                            delay(StatuslineDisplayTime);
                                        #endif

                                    }
                                myGNSS.setSerialRate(GPS_GNSS_Speed); // Now the GPS is communicating at the new speed.
                                GPSHWSERIAL.end();                    // Serial 7 end at 57600 baud.
                                GPSHWSERIAL.begin(GPS_GNSS_Speed);    // Serial 7 begin at new speed.
                            }

                        GPS_GNSS_Present = true; // GPS is present.
                        break; // Break out of the do loop.
                    }
                if (verboseDisplay == true)
                    {
                        Serial.println(F("- GPS/GNSS 57600 baud connection failed...\n"));
                        #if defined(STATUS_LINE_OUTPUT)
                            clearStatusLine();  // Clear any leftovers in the status line.
                            tft.printStatusLine(0,myColors[1],myColors[0],"- GPS/GNSS 57600 baud connection failed...");
                            delay(StatuslineDisplayTime);
                        #endif
                    }
                    

                GPS_GNSS_Present = false;  // No GPS is present.

                myGNSS.end();  // This clears and frees any buffers allocated in .begin.
                GPSHWSERIAL.end();  // Serial 7 end at 57600 baud.

                wdt.feed(); // Kick the dog, its set to reset the teensy in 12 seconds.

                /***********************************************************************************/
                /************************** Try connecting at 115200 baud.**************************/
                /***********************************************************************************/

                if (verboseDisplay == true)
                    {
                        Serial.println(F("- GPS/GNSS: Trying 115200 baud..."));
                        #if defined(STATUS_LINE_OUTPUT)
                            clearStatusLine();  // Clear any leftovers in the status line.
                            tft.printStatusLine(0,myColors[1],myColors[0],"- GPS/GNSS: trying 115200 baud...");
                            delay(StatuslineDisplayTime);
                        #endif
                    }

                GPSHWSERIAL.begin(115200ul);
                myGNSS.setFileBufferSize(SERIAL7_RX_BUFFER_SIZE); // Set the File Buffer size to SERIAL7_RX_BUFFER_SIZE, this must be done before .begin.

                if (verboseDisplay == true)
                    {
                        Serial.print(F("- The file buffer size is: "));
                        Serial.println(myGNSS.getFileBufferSize());
                    }

                if (myGNSS.begin(GPSHWSERIAL) == true)
                    {  // Success! Connected at 115200 baud.
                        if (GPS_GNSS_Speed == 115200ul)
                            {
                                if (verboseDisplay == true)
                                    {
                                        Serial.println("- GPS/GNSS: Already connected at the desired speed, (115200), no need to change to new baud rate...");
                                        #if defined(STATUS_LINE_OUTPUT)
                                            clearStatusLine();  // Clear any leftovers in the status line.
                                            tft.printStatusLine(0,myColors[1],myColors[0],"- GPS/GNSS: trying 115200 baud...");
                                            delay(StatuslineDisplayTime);
                                        #endif 
                                    }
                            }
                        else
                            {
                                if (verboseDisplay == true)
                                    {
                                        Serial.printf("- GPS/GNSS: Connected at 115200 baud, switching to %u baud...\n", GPS_GNSS_Speed);
                                        #if defined(STATUS_LINE_OUTPUT)
                                            clearStatusLine();  // Clear any leftovers in the status line.
                                            tft.printStatusLine(0,myColors[1],myColors[0],"- GPS/GNSS: trying 115200 baud...");
                                            delay(StatuslineDisplayTime);
                                        #endif 
                                    }
                                myGNSS.setSerialRate(GPS_GNSS_Speed); // Now the GPS is communicating at the new speed.
                                GPSHWSERIAL.end();                    // Serial 7 end at 115200 baud.
                                GPSHWSERIAL.begin(GPS_GNSS_Speed);    // Serial 7 begin at new speed.
                            }
                        
                        GPS_GNSS_Present = true;  // GPS is present.
                        break;  // Break out of the do loop.
                    }

                if (verboseDisplay == true)
                    {
                        Serial.println(F("- GPS/GNSS 115200 baud connection failed...\n"));
                        #if defined(STATUS_LINE_OUTPUT)
                            clearStatusLine();  // Clear any leftovers in the status line.
                            tft.printStatusLine(0,myColors[1],myColors[0],"- GPS/GNSS 115200 baud connection failed...");
                            delay(StatuslineDisplayTime);
                        #endif
                    }
        
                GPS_GNSS_Present = false;  // No GPS is present.

                myGNSS.end();  // This clears and frees any buffers allocated in .begin.
                GPSHWSERIAL.end();  // Serial 7 end at 115200 baud.

                /***********************************************************************************/
                /************************** Try connecting at 230400 baud.**************************/
                /***********************************************************************************/

                if (verboseDisplay == true)
                    {
                        Serial.println(F("- GPS/GNSS: Trying 230400 baud...\n"));
                        #if defined(STATUS_LINE_OUTPUT)
                            clearStatusLine();  // Clear any leftovers in the status line.
                            tft.printStatusLine(0,myColors[1],myColors[0],"- GPS/GNSS 115200 baud connection failed...");
                            delay(StatuslineDisplayTime);
                        #endif
                    }

                GPSHWSERIAL.begin(230400ul);
                myGNSS.setFileBufferSize(SERIAL7_RX_BUFFER_SIZE); // Set the File Buffer size to SERIAL7_RX_BUFFER_SIZE, this must be done before .begin.

                if (verboseDisplay == true)
                    {
                        Serial.print(F("- The file buffer size is: "));
                        Serial.println(myGNSS.getFileBufferSize());
                    }
                    

                if (myGNSS.begin(GPSHWSERIAL) == true)
                    {  // Success, connected at 230400 baud.
                        if (GPS_GNSS_Speed == 230400ul)
                            {
                                if (verboseDisplay == true)
                                    {
                                        Serial.println("- GPS/GNSS: Already connected at desired speed, (230400) speed, no need to change to new baud rate...");
                                        #if defined(STATUS_LINE_OUTPUT)
                                            clearStatusLine(); // Clear any leftovers in the status line.
                                            tft.printStatusLine(0, myColors[1], myColors[0], "GPS/GNSS: 115200 baud is working...");
                                            delay(StatuslineDisplayTime);
                                        #endif
                                    }
                            }
                        else
                            {
                                if (verboseDisplay == true)
                                    {
                                        Serial.printf("- GPS/GNSS: Connected at 230400 baud, switching to %u baud...\n", GPS_GNSS_Speed);
                                        #if defined(STATUS_LINE_OUTPUT)
                                            clearStatusLine(); // Clear any leftovers in the status line.
                                            tft.printStatusLine(0, myColors[1], myColors[0], "GPS/GNSS: 115200 baud is working...");
                                            delay(StatuslineDisplayTime);
                                        #endif
                                    }
                                myGNSS.setSerialRate(GPS_GNSS_Speed); // Now the GPS is communicating at the new speed.
                                GPSHWSERIAL.end();                    // Serial 7 end at 230400 baud.
                                GPSHWSERIAL.begin(GPS_GNSS_Speed);    // Serial 7 begin at new speed.
                            }
                        
                        GPS_GNSS_Present = true;  // GPS is present.
                        break;  // Break out of the Do loop
                    }

                if (verboseDisplay == true)
                    {
                        Serial.println(F("- No GPS/GNSS serial connected at 230400 baud...\n"));
                        #if defined(STATUS_LINE_OUTPUT)
                            clearStatusLine();  // Clear any leftovers in the status line.
                            tft.printStatusLine(0,myColors[1],myColors[0],"No GPS/GNSS serial connected at 230400 baud...");
                            delay(StatuslineDisplayTime);
                        #endif 
                    }

                GPS_GNSS_Present = false;  // No GPS is present.

                myGNSS.factoryReset();
                delay(50);         // Wait a bit before trying again.
                myGNSS.end();      // This clears and frees any buffers allocated in .begin.
                GPSHWSERIAL.end(); // Serial 7 end at 230400 baud.

                wdt.feed(); // Kick the dog, its set to reset the teensy in 12 seconds.
            }
        while ( ( (millis() - debug_start) <= 30000UL) );
  
        if (GPS_GNSS_Present == true)
            {
                if( !myGNSS.disableNMEAMessage(COM_TYPE_NMEA, COM_PORT_UART1 ) )  // Disable All NMEA Child Messages Command
                    {
                        if (verboseDisplay == true)
                            {
                                Serial.println(F("\n- Set Disable NMEA Message failed..."));
                            }
                        SetDisableNMEAMessageComplete = false;
                    }
                else
                    {
                        if (verboseDisplay == true)
                            {
                                Serial.println(F("\n- Setting Disable NMEA Message was successful ..."));
                            }

                        SetDisableNMEAMessageComplete = true;
                    }

                if(!myGNSS.setUART1Output(COM_TYPE_UBX))  //Set the UART port to output UBX only
                    {
                        if (verboseDisplay == true)
                            {
                                Serial.println(F("\n- Set UART1 as GPS Output failed..."));
                            }

                        UARTOneOutputComplete = false;
                    }
                else
                    {
                        if (verboseDisplay == true)
                            {
                                Serial.println(F("\n- Setting UART1 as GPS Output was successful ..."));
                            }

                        UARTOneOutputComplete = true;
                    }
                wdt.feed(); // Kick the dog, its set to reset the teensy in 12 seconds.

                if(!myGNSS.setNavigationFrequency( 2 ))  //Produce two solutions per second
                    {
                        if (verboseDisplay == true)
                            {
                                Serial.println(F("\n- Set Navigation Frequency of 2 per second failed..."));
                            }

                        SetNavFreqComplete = false;
                    }
                else
                    {
                        if (verboseDisplay == true)
                            {
                                Serial.println(F("\n- Setting Navigation Frequency of 2 per second was successful ..."));
                            }

                        SetNavFreqComplete = true;
                    }

                /// To Use the GPS interrupt, set the USINGGPSINTERRUPT flag in the TestingTFT.h file true.
                #if defined(USINGGPSINTERRUPT)
                    UBX_CFG_TP5_data_t timePulseParameters;
                    if( !myGNSS.getTimePulseParameters(&timePulseParameters) ) // Get the time pulse parameters
                        {
                            if (verboseDisplay == true)
                                {
                                    Serial.println(F("- getTimePulseParameters failed!..."));
                                }
                                                               
                            getTimePulseParameters = false;
                        }
                    else
                        {
                            if (verboseDisplay == true)
                                {
                                    Serial.println(F("- getTimePulseParameters was successful ..."));
                                }
                            getTimePulseParameters = true;
                        }

                    if (verboseDisplay == true)
                        {
                            // Print the CFG TP5 version
                            Serial.print(F("UBX_CFG_TP5 version: "));
                            Serial.println(timePulseParameters.version);
                        }

                    timePulseParameters.tpIdx = 0; // Select the TIMEPULSE pin

                    // timePulseParameters.tpIdx = 1; // Or we could select the TIMEPULSE2 pin instead, if the module has one
                    // We can configure the time pulse pin to produce a defined frequency or period
                    // Here is how to set the frequency:
                    // While the module is _locking_ to GNSS time, make it generate 2kHz
                    
                    timePulseParameters.freqPeriod = 2000;          // Set the frequency/period to 2000Hz
                    timePulseParameters.pulseLenRatio = 0x55555555; // Set the pulse ratio to 1/3 * 2^32 to produce 33:67 mark:space

                    // When the module is _locked_ to GNSS time, make it generate 1kHz
                    timePulseParameters.freqPeriodLock = 1000;          // Set the frequency/period to 1000Hz
                    timePulseParameters.pulseLenRatioLock = 0x80000000; // Set the pulse ratio to 1/2 * 2^32 to produce 50:50 mark:space

                    timePulseParameters.flags.bits.active = 1;         // Make sure the active flag is set to enable the time pulse. (Set to 0 to disable.)
                    timePulseParameters.flags.bits.lockedOtherSet = 1; // Tell the module to use freqPeriod while locking and freqPeriodLock when locked to GNSS time
                    timePulseParameters.flags.bits.isFreq = 1;         // Tell the module that we want to set the frequency (not the period)
                    timePulseParameters.flags.bits.isLength = 0;       // Tell the module that pulseLenRatio is a ratio / duty cycle (* 2^-32) - not a length (in us)
                    timePulseParameters.flags.bits.polarity = 1;       // Tell the module that we want the rising edge at the top of second. (Set to 0 for falling edge.)

                    // Now set the time pulse parameters
                    if (myGNSS.setTimePulseParameters(&timePulseParameters) == false)
                        {
                            if (verboseDisplay == true)
                                {
                                    Serial.println(F("setTimePulseParameters failed!"));
                                }
                        }
                    else
                        {
                            if (verboseDisplay == true)
                                {
                                    Serial.println(F("Success!"));
                                }
                        }

                    wdt.feed(); // Kick the dog, its set to reset the teensy in 12 seconds.

                #endif
                /*
                if( !myGNSS.setAutoPVT(true) ) //Tell the GNSS to "send" each solution
                    {
                        #if defined(DEBUG_RESTARTGPS_GPSMODULE_DEBUG)
                            Serial.println(F("- Set Auto PVT failed..."));   
                        #endif
                        SetAutoPvtComplete = false;
                    }
                else
                    {
                        #if defined(DEDEBUG_RESTARTGPS_GPSMODULE_DEBUG)
                            Serial.println(F("- Setting Auto PVT was successful ..."));   
                        #endif
                        SetAutoPvtComplete = true;
                    }
                */
                if(!myGNSS.setAutoPVTcallbackPtr(&printPVTdata))  // Enable automatic NAV PVT messages with callback to printPVTdata.
                    {
                        if (verboseDisplay == true)
                            {
                                Serial.println(F("\n- Set Auto PVT callback Ptr failed..."));
                            }

                        SetAutoPVTCallbackPtrComplete = false;
                    }     
                else
                    {
                        if (verboseDisplay == true)
                            {
                                Serial.println(F("\n- Setting Auto PVT callback Ptr was successful ..."));
                            }

                        SetAutoPVTCallbackPtrComplete = true;
                    }

                wdt.feed(); // Kick the dog, its set to reset the teensy in 12 seconds.

                //myGNSS.saveConfiguration();                           //Save the current settings to flash and BBR
                //myGNSS.saveConfigSelective(VAL_CFG_SUBSEC_IOPORT);    //Save (only) the communications port settings to flash and BBR

                if ( /*(SetDisableNMEAMessageComplete == true) && */ (UARTOneOutputComplete == true) && (SetNavFreqComplete == true) && (SetAutoPVTCallbackPtrComplete == true)/* && (SetAutoPvtComplete == true)*/)
                    {
                        if (verboseDisplay == true)
                            {
                                Serial.println(F("\n- GPS/GNSS serial connected and working...\n"));
                                #if defined(STATUS_LINE_OUTPUT)
                                    clearStatusLine();  // Clear any leftovers in the status line.
                                    tft.printStatusLine(0,myColors[1],myColors[0],"GPS/GNSS serial connected and working...");
                                    delay(StatuslineDisplayTime);
                                #endif
                            }

                        GPS_GNSS_Present = true;
                    }
                else
                    {
                        if (verboseDisplay == true)
                            {
                                Serial.println(F("\n- GPS/GNSS serial connection failure...\n"));
                                #if defined(STATUS_LINE_OUTPUT)
                                    clearStatusLine();  // Clear any leftovers in the status line.
                                    tft.printStatusLine(0,myColors[1],myColors[0],"No GPS/GNSS serial connected...");
                                    delay(StatuslineDisplayTime);
                                #endif
                            }

                        GPS_GNSS_Present = false;  // No GPS is present
                    }

                if (warmstart)
                    {
                        if (verboseDisplay == true)
                            {
                                Serial.println(F("\nFeeding the Watch Dog...\n"));
                                #if defined(STATUS_LINE_OUTPUT)
                                    clearStatusLine();  // Clear any leftovers in the status line.
                                    tft.printStatusLine(0,myColors[1],myColors[0],"Feeding the Watch Dog...");
                                    delay(StatuslineDisplayTime);
                                #endif
                            }

                        wdt.feed();  // Kick the dog every 10 seconds, its set to reset the teensy in 15 seconds.

                    }
            }
        else
            {
                GPS_GNSS_Present = false;
                if (verboseDisplay == true)
                    {
                        Serial.println(F("\n- All Attemted Serial Speeds Failed, No GPS/GNSS serial connected...\n"));
                        #if defined(STATUS_LINE_OUTPUT)
                            clearStatusLine();  // Clear any leftovers in the status line.
                            tft.printStatusLine(0,myColors[2],myColors[11],"No GPS/GNSS serial connected...");
                            delay(StatuslineDisplayTime);
                        #endif
                    }

                if (warmstart)
                    {
                        if (verboseDisplay == true)
                            {
                                Serial.println(F("\nFeeding the Watch Dog...\n"));
                                #if defined(STATUS_LINE_OUTPUT)
                                    clearStatusLine();  // Clear any leftovers in the status line.
                                    tft.printStatusLine(0,myColors[1],myColors[0],"Feeding the Watch Dog...");
                                    delay(StatuslineDisplayTime);
                                #endif
                            }

                        wdt.feed();  // Kick the dog every 10 seconds, its set to reset the teensy in 15 seconds.

                    }
            }
   
    }


/*******************************************************************************************************************
* This Function prints "GPS Present", or "No GPS" on the TFT monitor.
*
* Needs:
*   uint16_t    xPos:       Starting X Position.
*   uint16_t    yPos:       Starting Y Position.
*   uint8_t     GpsStatus:  No GPS, GPS Present or Restarting GPS.  
* Returns:
*   Nothing.
*******************************************************************************************************************/
void tftPrintGPSPresentHeader(uint16_t xPos, uint16_t yPos, uint8_t GpsStatus)
    {
        clearTFTSensorData(xPos, yPos, XRIGHT - xPos, ( yPos + (fontYsize * 2) ) );

        switch (GpsStatus)
            {
                case 0:
                    tft.setCursor(xPos, yPos);
                    tft.print(F("No GPS"));
                    break;

                case 1:
                    tft.setCursor(xPos, yPos);
                    tft.print(F("GPS Present"));
                    break;

                case 2:
                    tft.setCursor(xPos, yPos);
                    tft.print(F("Restarting GPS"));
                    break;

                default:
                    tft.setCursor(xPos, yPos);
                    tft.print(F("No GPS"));
                    break;
            }

    }


/*******************************************************************************************************************
* This Function prints "No Valid Data" on the TFT monitor.
*
* Needs:
*   xPos:       Starting X Position.
*   yPos:       Starting Y Position.
* Returns:
*   Nothing.
*******************************************************************************************************************/
void tftPrintGPSNoValidData(uint16_t xPos, uint16_t yPos)
    {
        clearTFTSensorData( xPos, yPos, ( XRIGHT - xPos ), ( yPos + (fontYsize * 12) ) );  // Clear all the GPS Data
        tft.setCursor(xPos, yPos);
        tft.print(F("No Valid Data"));
    }


/*******************************************************************************************************************
* This Function prints "Restarting GPS" on the TFT monitor.
*
* Needs:
*   xPos:       Starting X Position.
*   yPos:       Starting Y Position.
* Returns:
*   Nothing.
*******************************************************************************************************************/
void tftPrintRestartGPS(uint16_t xPos, uint16_t yPos)
    {
        clearTFTSensorData( xPos, yPos, ( XRIGHT - xPos ), ( yPos + (fontYsize * 12) ) );  // Clear all the GPS Data
        tft.setCursor(xPos, yPos);
        tft.print(F("Restarting GPS"));
    }


/*******************************************************************************************************************
* This Function prints data from the GPS/GNSS to TFT:
*   Fix Type,
*   Number of *Satellites being used,
*   Latitude to 6 decimal places,
*   Longitude to 6 decimal places,
*   Altitude,
*   Speed,
*   Time,
*   Date.
*
*   on the TFT monitor.
* Needs:
*   X Position to start printing
*   Y Position to start printing
* Returns:
*   Nothing.
*******************************************************************************************************************/
void printGPSPositionOnTFT(void)
    {
        // Clear the TFT GPS data from the TFT Screen.
        clearTFTSensorData( ( XRIGHT - ( Xsize * 12) ), ( YMIDDLE - (Ysize) ), XRIGHT - ( XRIGHT - ( Xsize * 12) ), ( ( YMIDDLE - (Ysize) ) + (fontYsize * 6) ) );
    
        // Move Cursor to initial coordinates for the GPS data on the TFT.
        tft.setCursor ( ( XRIGHT - ( Xsize * 12 ) ), ( YMIDDLE - (Ysize) ) );

        if (gpsUBXDataStruct.fixType != NO_FIX)
            {
                tft.print(F("FixType: "));  // Print the Heading.
                switch (gpsUBXDataStruct.fixType)
                    {
                        case NO_FIX:
                            tft.print(F("NO FIX"));  // Print the Heading.
                            break;
                        
                        case DEAD_RECKONING_ONLY:
                            tft.print(F("DR ONLY"));  // Print the Heading.
                            break;
                        
                        case TWO_D_FIX:
                            tft.print(F("2D-Fix"));  // Print the Fix Type.
                            break;
                        
                        case THREE_D_FIX:
                            tft.print(F("3D-Fix"));  // Print the Fix Type.
                            break;
                        
                        case GNSS_DR_COMBINED:
                            tft.print(F("GNSS_DR_COMBINED"));  // Print the Fix Type.
                            break;
                        
                        case TIME_FIX_ONLY:
                            tft.print(F("TIME FIX ONLY"));  // Print the Heading.
                            break;

                        default:
                            tft.print(F("NO FIX"));  // Print the Heading.
                            break;
                    }

                tft.setCursor ( ( XRIGHT - ( Xsize * 12 ) ), ( YMIDDLE  ) );  // Step down one line (Y) to print the number of Sats.
                tft.print(F("Sats: "));  // Print the Heading.
                tft.print(gpsUBXDataStruct.numSV, DEC);  // Print the Number of Satellites Used.
    
                tft.setCursor ( ( XRIGHT - ( Xsize * 12 ) ), ( YMIDDLE + ( Ysize ) ) );  // Step down two lines (Y) to print the Longitude.
                tft.print(F("Lat: "));  // Print the Heading.
                tft.print( ( ((float)gpsUBXDataStruct.lat) ), 6);  // Print the Latitude.
                LATITUDE = gpsUBXDataStruct.lat;  // Place this Latitude in the LATITUDE variable.
    
                tft.setCursor ( ( XRIGHT - ( Xsize * 12 ) ), (YMIDDLE + (2 * ( Ysize )) ) );  // Step down three lines (Y) to print the Longitude.
                tft.print(F("Lon: "));  // Print the Heading.
                tft.print( ( ((float)gpsUBXDataStruct.lon) ), 6);  // Print the Longitude (the value received has been multiplied by 1e7 to avoid decimal places).
                LONGITUDE = gpsUBXDataStruct.lon;  // Place this Latitude in the LONGITUDE variable.
    
                tft.setCursor ( ( XRIGHT - ( Xsize * 12 ) ), (YMIDDLE + (3 * ( Ysize )) ) );  // Step down four lines (Y) to print the Altitude.
                tft.print(F("Alt: "));  // Print the Heading.
                tft.print( ( ((float)gpsUBXDataStruct.hMSL) ), 1 );  // Print the Altitude (the value is in millimeters), to convert millimeters to feet divide the value by 304.8.
    
                tft.setCursor ( ( XRIGHT - ( Xsize * 12 ) ), (YMIDDLE + (4 * ( Ysize )) ) );  // Step down five lines (Y) to print the speed.
                tft.print(F("Spd: "));  // Print the Speed in MPH.
                tft.print( ( 2.23694F * ((float)gpsUBXDataStruct.gSpeed) ), 1 );  // Convert the speed value in m/sec by 2.23694 to get miles per hour.
            }
        else
            {
                tft.print(F("NO FIX"));  // No fix means there is no valid geoposition data.
            }

        if (gpsUBXDataStruct.validTime == true)
            {
                tft.setCursor ( ( XRIGHT - ( Xsize * 12 ) ), (YMIDDLE + (5 * ( Ysize )) ) );  // Step down six lines (Y) to print the time.
                tft.print(F("Time: "));  // Print the Time.
                if (gpsUBXDataStruct.hour < 10) tft.print(F("0")); // Print a leading zero if required
                tft.print(gpsUBXDataStruct.hour);

                tft.print(F(":"));

                if (gpsUBXDataStruct.min < 10) tft.print(F("0")); // Print a leading zero if required
                tft.print(gpsUBXDataStruct.min);

                tft.print(F(":"));

                if (gpsUBXDataStruct.sec < 10) tft.print(F("0")); // Print a leading zero if required
                tft.print(gpsUBXDataStruct.sec);

                /*
                tft.print(F(":"));
                if (gpsUBXDataStruct.iTOW < 100) tft.print(F("0")); // Print the trailing zeros correctly
                if (gpsUBXDataStruct.iTOW < 10) tft.print(F("0"));
                tft.print(gpsUBXDataStruct.iTOW);
                tft.println(F(" UTC or GMT"));
                */
            }
        else
            {
                tft.setCursor ( ( XRIGHT - ( Xsize * 12 ) ), (YMIDDLE + (5 * ( Ysize )) ) );  // Step down six lines (Y) to print the time.
                tft.print(F("Time not Valid")); 
            }
        
        if (gpsUBXDataStruct.validDate == true)
            {
                tft.setCursor ( ( XRIGHT - ( Xsize * 12 ) ), (YMIDDLE + (6 * ( Ysize )) ) );  // Step down seven lines (Y) to print the date.
                tft.print(F("Date: "));  // Print the Date.
                if (gpsUBXDataStruct.month < 10) tft.print(F("0")); // Print a leading zero if required
                tft.print(gpsUBXDataStruct.month);

                tft.print(F("/"));

                if (gpsUBXDataStruct.day < 10) tft.print(F("0")); // Print a leading zero if required
                tft.print(gpsUBXDataStruct.day);

                tft.print(F("/"));

                tft.println(gpsUBXDataStruct.year);
            }
        else
            {
                tft.setCursor ( ( XRIGHT - ( Xsize * 12 ) ), (YMIDDLE + (6 * ( Ysize )) ) );  // Step down seven lines (Y) to print the date.
                tft.print(F("Date not Valid"));
            } 
    }


/*******************************************************************************************************************
* This Function prints data from the GPS/GNSS to the Monitor:
*   Fix Type,
*   Number of *Satellites being used,
*   Latitude to 6 decimal places,
*   Longitude to 6 decimal places,
*   Altitude,
*   Speed,
*   Time,
*   Date.
*
*   on the TFT monitor.
* Needs:
*   X Position to start printing
*   Y Position to start printing
* Returns:
*   Nothing.
*******************************************************************************************************************/
void printGPSPositionOnMonitor(void)
    {
        Serial.println("");  // Print to the next line.

        if (gpsUBXDataStruct.fixType != NO_FIX)
            {
                Serial.print(F("FixType: "));  // Print the Heading.
                switch (gpsUBXDataStruct.fixType)
                    {
                        case NO_FIX:
                            Serial.println(F("NO FIX"));  // Print the Heading.
                            break;
                        
                        case DEAD_RECKONING_ONLY:
                            Serial.println(F("DR ONLY"));  // Print the Heading.
                            break;
                        
                        case TWO_D_FIX:
                            Serial.println(F("2D-Fix"));  // Print the Fix Type.
                            break;
                        
                        case THREE_D_FIX:
                            Serial.println(F("3D-Fix"));  // Print the Fix Type.
                            break;
                        
                        case GNSS_DR_COMBINED:
                            Serial.println(F("GNSS_DR_COMBINED"));  // Print the Fix Type.
                            break;
                        
                        case TIME_FIX_ONLY:
                            Serial.println(F("TIME FIX ONLY"));  // Print the Heading.
                            break;

                        default:
                            Serial.println(F("NO FIX"));  // Print the Heading.
                            break;
                    }

                Serial.print("Sats: ");  // Print the Heading.
                Serial.println(gpsUBXDataStruct.numSV, DEC);  // Print the Number of Satellites Used.
    
                Serial.print("Lat: ");  // Print the Heading.
                Serial.println( ( ((float)gpsUBXDataStruct.lat) ), 6);  // Print the Latitude.
    
                Serial.print("Lon: ");  // Print the Heading.
                Serial.println( ( ((float)gpsUBXDataStruct.lon) ), 6);  // Print the Longitude (the value received has been multiplied by 1e7 to avoid decimal places).
    
                Serial.print("Alt: ");  // Print the Heading.
                Serial.println( ( ((float)gpsUBXDataStruct.hMSL) ), 1 );  // Print the Altitude (the value is in millimeters), to convert millimeters to feet divide the value by 304.8.
    
                Serial.print("Spd: ");  // Print the Speed in MPH.
                Serial.println( ( 2.23694F * ((float)gpsUBXDataStruct.gSpeed) ), 1 );  // Convert the speed value in m/sec by 2.23694 to get miles per hour.
            }
        else
            {
                Serial.println("NO FIX");  // No fix means there is no valid geoposition data.
            }

        if (gpsUBXDataStruct.validTime == true)
            {
                Serial.print("Time: ");  // Print the Time.
                if (gpsUBXDataStruct.hour < 10) Serial.print("0"); // Print a leading zero if required
                Serial.print(gpsUBXDataStruct.hour);

                Serial.print(":");

                if (gpsUBXDataStruct.min < 10) Serial.print("0"); // Print a leading zero if required
                Serial.print(gpsUBXDataStruct.min);

                Serial.print(F(":"));

                if (gpsUBXDataStruct.sec < 10) Serial.print("0"); // Print a leading zero if required
                Serial.println(gpsUBXDataStruct.sec);

                /*
                Serial.print(F(":"));
                if (gpsUBXDataStruct.iTOW < 100) Serial.print(F("0")); // Print the trailing zeros correctly
                if (gpsUBXDataStruct.iTOW < 10) Serial.print(F("0"));
                Serial.print(gpsUBXDataStruct.iTOW);
                Serial.println(F(" UTC or GMT"));
                */
            }
        else
            {
                Serial.println("Time not Valid"); 
            }
        
        if (gpsUBXDataStruct.validDate == true)
            {
                Serial.print("Date: ");  // Print the Date.
                if (gpsUBXDataStruct.month < 10) Serial.print("0"); // Print a leading zero if required
                Serial.print(gpsUBXDataStruct.month);

                Serial.print(F("/"));

                if (gpsUBXDataStruct.day < 10) Serial.print("0"); // Print a leading zero if required
                Serial.print(gpsUBXDataStruct.day);

                Serial.print(F("/"));

                Serial.println(gpsUBXDataStruct.year);
            }
        else
            {
                Serial.println("Date not Valid");
            } 
    }


/***************************************************************************************************************
* This function updates the internal clock of the DS3231 Clock from the GPS Time.
*
* Needs:
*   Nothing
* Returns:
*   boolean:
*       false if success.
*       true if error.
***************************************************************************************************************/
bool updateTimeFromGPS(void)
    {
        uint8_t WeekDay;
        time_t tempTimeTStorage;

        #if defined(DEBUG28)
            Serial.println("\nThis is the updateTimeFromGPS function...");
            Serial.print(F("This is the Size of the gpsUBXDataStruct Struct: "));
            Serial.println(sizeof(gpsUBXDataStruct));  // Print the size of the uBloxData Struct.
        #endif

        WeekDay = tm.Wday;  // Save the Week Day in this temp location.
        
        #if defined(DEBUG28)
            Serial.println(F("Checking the time and date validity..."));
        #endif

        if( (gpsUBXDataStruct.validTime == true) && (gpsUBXDataStruct.validDate == true) )  // These codes mean the time & date are accurate.
            {
                #if defined(DEBUG28)
                    Serial.print(F("Found Good Validity Code: "));
                    Serial.println(validityCode, HEX);

                    Serial.print(F("This is the Hour reported from the GPS: "));
                    Serial.println(gpsUBXDataStruct.hour, DEC);

                    Serial.print(F("This is the Minute reported from the GPS: "));
                    Serial.println(gpsUBXDataStruct.min, DEC);

                    Serial.print(F("This is the Seconds reported from the GPS: "));
                    Serial.println(gpsUBXDataStruct.sec, DEC);

                    Serial.print(F("This is the Month reported from the GPS: "));
                    Serial.println(gpsUBXDataStruct.month, DEC);

                    Serial.print(F("This is the Day reported from the GPS: "));
                    Serial.println(gpsUBXDataStruct.day, DEC);

                    Serial.print(F("This is the Year reported from the GPS: "));
                    Serial.println(gpsUBXDataStruct.year, DEC);

                    Serial.println(F("Now putting the Time and Date into the tm elements struct..."));
                #endif
                        
                    tm.Hour = gpsUBXDataStruct.hour;
                    tm.Minute = gpsUBXDataStruct.min;
                    tm.Second = (gpsUBXDataStruct.sec);  // Add one second to compensate for difference between when GPS reading was taken and when time is used to set clock.
                    
                    tm.Day = gpsUBXDataStruct.day;
                    tm.Month = gpsUBXDataStruct.month;
                    tm.Year = CalendarYrToTm(gpsUBXDataStruct.year);  // This converts the 4 digit year of the GPS Module to 2 digits for the DS3231.
            
                    /*----------------------------------------------------------------------*
                        * Convert the given UTC time to local time, standard or                *
                        * daylight time, as appropriate.                                       *
                        *----------------------------------------------------------------------*/
                    #if defined(DEBUG28)
                        Serial.println(F("Now Converting tmElements struct into a Time_T (UNIX Time)..."));
                    #endif
                    tempTimeTStorage = makeTime(tm);  // Converts tmElements struct into a Time_T (UNIX Time), LastTimeSetByClock is a Time_T (UNIX Time) variable.

                    #if defined(DEBUG28)
                        Serial.println(F("Now converting the clock Time to local time..."));
                    #endif
                    tempTimeTStorage = (*tz).toLocal(tempTimeTStorage, &tcr);  // This will convert the clock Time to local time.

                    #if defined(DEBUG28)
                        Serial.println(F("Now Converting the Time_t Unix Time to a tmElements struct..."));
                    #endif
                    breakTime(tempTimeTStorage, tm);  // This Converts the Time_t Unix Time to a tmElements struct.

                    #if defined(DEBUG28)
                        Serial.println(F("This is the Time and Date after conversion..."));

                        Serial.print(F("This is the Hour:Minutes:Seconds after conversion: "));
                        Serial.print(tm.Hour, DEC);
                        Serial.print(F(":"));
                        Serial.print(tm.Minute, DEC);
                        Serial.print(F(":"));
                        Serial.println(tm.Second, DEC);

                        Serial.print(F("This is the Day/Month/Year after conversion: "));
                        Serial.print(tm.Month, DEC);
                        Serial.print(F("/"));
                        Serial.print(tm.Day, DEC);
                        Serial.print(F("/"));
                        Serial.println(tm.Year, DEC);
                    #endif
                
                    tm.Wday = WeekDay;
            
                    #if defined(DEBUG28)                   
                        Serial.print(F("Valid Date flag: "));
                        Serial.print(gpsUBXDataStruct.validDate,BIN);   ///< [s], Seconds of minute, range 0..60 (UTC)
                        Serial.println(F(" BIN"));

                        Serial.print(F("Valid Time flag: "));
                        Serial.print(gpsUBXDataStruct.validTime,BIN);   ///< [s], Seconds of minute, range 0..60 (UTC)
                        Serial.println(F(" BIN"));

                        Serial.print(F("Fully Resolved flag: "));
                        Serial.print(gpsUBXDataStruct.fullyResolved,BIN);   ///< [s], Seconds of minute, range 0..60 (UTC)
                        Serial.println(F(" BIN"));
                    #endif
            
                    // and configure the DS1307 RTC with this info
                    if (!RTC.write(tm))
                        {
                            #if defined(DEBUG28)
                                Serial.println(F("No DS3231 Present on the Bus!\n"));
                            #endif
                            return true;
                        }
            
                    statusDotColor = DOT_GREEN;
                    UTCTimeCorrected = true;
                    #if defined(DEBUG28)
                        Serial.println(F("Setting DS3231 Time from GPS was Successful!"));
                        Serial.print(F("statusDotColor is: "));
                        Serial.println(statusDotColor);
                        Serial.print(F("UTCTimeCorrected flag: "));
                        Serial.println(UTCTimeCorrected);
                        Serial.println(F(""));
                    #endif
                    numberOfBadPackets = 0;
                    return false;  // Success in setting time from GPS!
            }
        else
            {
                statusDotColor = DOT_YELLOW;
                UTCTimeCorrected = false;
                #if defined(DEBUG28)
                    Serial.println(F("uBlox Data is NOT Valid!"));
                    Serial.print(F("statusDotColor is: "));
                    Serial.println(statusDotColor);
                    Serial.print(F("UTCTimeCorrected flag: "));
                    Serial.println(UTCTimeCorrected);
                    Serial.println(F(""));
                #endif
                return true;
            }

    }

#if defined(TMP117_INSTALLED)
    /***************************************************************************************************************
    * This function prints the Temperature for the TMP117 High Res Temp Sensor
    *        at the top left of the TFT Screen.
    *   Clear TFT Sensor Data requires:
    *       xPos:       Starting X Position.
    *       yPos:       Starting Y Position.
    *       Width:      Width of the blanking rectangle.
    *       Height:     Height of the blanking rectangle.
    *
    *   Requires:
    *       xPos:            X (Horizontal) position on the tft screen.
    *       yPos:            Y (Vertical) position on the tft screen.
    *       inDegreesF:      Boolean, if true temperature is in Degrees F, if false it is in Degrees C.
    *       offset_temp:     The BME680 calibration offset temperature in °C to print in floating point format.
    *
    *   Returns:
    *       Nothing
    *
    ***************************************************************************************************************/
    void displayTMP117Temp(uint16_t xPos, uint16_t yPos, bool inDegreesF, float offset_temp)
        {
            clearTFTSensorData(xPos, yPos, (fontXsize * 28), (fontYsize * 4) );  // This is 24 characters wide and two characters high, starting at 0,0.

            tft.setCursor (xPos, yPos);  // Set the cursor to the first printing position on TFT.
            
            if (inDegreesF == true)
                {
                    tft.print(F("TMP117Temp: "));  // Print TMP117 Temperature on TFT with trailing space(12 chars).
                    tft.print(SensorStruct.tmp117TempF, 2);  // Print the temperature with two decimal places(6 chars).
                    tft.print(F(" deg F"));  // Tack on degrees F to the line(6 chars).
                    tft.setCursor (xPos, (yPos + (fontYsize * 2)));  // Set the cursor to the second line on TFT.
                    tft.print(F("BME680 Cal. Offset in F: "));
                    tft.print( ( ( offset_temp * 1.8 )), 2);
                }
            else
                {
                    tft.print(F("TMP117Temp: "));  // Print TMP117 Temperature on TFT with trailing space(12 chars).
                    tft.print(SensorStruct.tmp117TempC, 2);  // Print the temperature with two decimal places(6 chars).
                    tft.print(F(" deg C"));  // Tack on degrees C to the line(6 chars).
                    tft.setCursor (xPos, (yPos + (fontYsize * 2)));  // Set the cursor to the second line on TFT.
                    tft.print(F("BME680 Cal. Offset in C: "));
                    tft.print(offset_temp, 2);
                }
        }
#endif


#if defined(TSL2561_INSTALLED)
    // Print the TSL 2561 error status on the serial monitor.
    /// TODO: change return value to return the error to the caller.
    void showError( Tsl2561 &tsl )
        {
            Tsl2561::status_t status = tsl.status();

            Serial.printf("- TSL2561 Error was %u: ", status);
            switch( status )
                {
                    case Tsl2561::ERR_OK: Serial.println("None"); break;
                    case Tsl2561::ERR_RW: Serial.println("Read/Write"); break;
                    case Tsl2561::ERR_BUSY: Serial.println("Busy"); break;
                    case Tsl2561::ERR_GONE: Serial.println("Gone"); break;
                    case Tsl2561::ERR_GENERAL: Serial.println("General"); break;
                    default: Serial.println("Unknown"); break;
                }
        }


    void testSensitivity( Tsl2561 &tsl, uint8_t newGain, Tsl2561::exposure_t newExp )
        {
            if( tsl.on() )
                {
                    uint32_t start = millis();

                    #if defined(DEBUG_TSL2561_CODE)
                        Serial.printf("- Chip powered on at %lu\n", start);
                    #endif

                    bool chipGain;
                    Tsl2561::exposure_t chipExp;
                    bool change = true;
                    if( tsl.getSensitivity(chipGain, chipExp) )
                        {
                            if( chipGain == newGain && chipExp == newExp )
                                {
                                    change = false;
                                }
                        }
                    else
                        {
                            #if defined(DEBUG_TSL2561_CODE)
                                Serial.print("- getSensitivity failed. ");
                                showError(tsl);

                            #endif
                        }

                    bool check = true;
                    if( change )
                        {
                            if( tsl.setSensitivity(newGain, newExp) )
                                {
                                    #if defined(DEBUG_TSL2561_CODE)
                                        Serial.printf("- New gain = %d, exposure = 0x%02x\n", newGain, newExp);
                                    #endif
                                }
                            else
                                {
                                    check = false;
                                    #if defined(DEBUG_TSL2561_CODE)
                                        Serial.print("- setSensitivity failed. ");
                                        showError(tsl);

                                    #endif
                                }
                        }

                    if( check )
                        {
                            uint16_t ir, full = 0;

                            while( !full && millis() - start < 1000 )
                                {
                                    if( !tsl.fullLuminosity(full) )
                                        {
                                            #if defined(DEBUG_TSL2561_CODE)
                                                Serial.print("- Check full luminosity failed. ");
                                                showError(tsl);

                                            #endif
                                        }
                                    if( full )
                                        {
                                            if( !tsl.irLuminosity(ir) )
                                                {
                                                    #if defined(DEBUG_TSL2561_CODE)
                                                        Serial.print("- Check ir luminosity failed. ");
                                                        showError(tsl);

                                                    #endif
                                                }
                                        }
                                    else
                                        {
                                            delay(10);
                                        }
                                }

                            if( !full )
                                {
                                    #if defined(DEBUG_TSL2561_CODE)
                                        Serial.println("- No luminosity reading after 1s. Too dark?");
                                    #endif
                                }
                            else
                                {
                                    #if defined(DEBUG_TSL2561_CODE)
                                        Serial.printf("- Got luminosity after %lu ms. Full spectrum is %u and IR only is %u\n", (unsigned long)millis() - start, full, ir);
                                    #endif
                                }
                        }

                    if( !tsl.off() )
                        {
                            #if defined(DEBUG_TSL2561_CODE)
                                Serial.print("- Power off failed. ");
                                showError(tsl);
                            #endif
                                
                        }
                }
            else
                {
                    #if defined(DEBUG_TSL2561_CODE)
                        Serial.print("- Power on failed. ");
                        showError(tsl);
                    #endif
                        
                }
        }


    bool testPackage( Tsl2561 &tsl )
        {
            uint8_t id;
            if( tsl.id(id) )
                {
                    #if defined(DEBUG_TSL2561_CODE)
                        Serial.printf("- Chip has type %02x and revision %x\n", Tsl2561::type(id), Tsl2561::revision(id));
                        if (Tsl2561::packageT_FN_CL(id))
                            {
                                Serial.println("- Chip is a T, FN or CL type package");
                            }
                        else if( Tsl2561::packageCS(id) )
                            {
                                Serial.println("- Chip is a CS type package");
                            }
                        else
                            {
                                Serial.println("- Chip is an unknown package");
                            }
                    #endif
                    return true;
                }
            else
                {
                    #if defined(DEBUG_TSL2561_CODE)
                        Serial.print("- Get Chip ID failed. ");
                        showError(tsl);
                    #endif
                }
            return false;
        }


    void test( Tsl2561 &tsl )
        {
            bool ok = tsl.available();

            #if defined(DEBUG_TSL2561_CODE)
                Serial.printf("- Testing Tsl2561 at address: %02x - %sFound: \n", tsl.address(), ok ? "" : "NOT ");
            #endif
            if( ok )
                {
                    if( testPackage(tsl) )
                        {
                            testSensitivity(tsl, Tsl2561::GAIN_OFF, Tsl2561::EXP_402);
                            testSensitivity(tsl, Tsl2561::GAIN_ON,  Tsl2561::EXP_402);
                            testSensitivity(tsl, Tsl2561::GAIN_OFF, Tsl2561::EXP_101);
                            testSensitivity(tsl, Tsl2561::GAIN_ON,  Tsl2561::EXP_101);
                            testSensitivity(tsl, Tsl2561::GAIN_OFF, Tsl2561::EXP_14);
                            testSensitivity(tsl, Tsl2561::GAIN_ON,  Tsl2561::EXP_14);
                        }
                }
            else
                {
                    #if defined(DEBUG_TSL2561_CODE)
                        showError(tsl);
                    #endif
                }
        }
#endif


#if defined(BME680_INSTALLED)
    /***************************************************************************************************************
    * This function prints Humidity, Pressure, Air Quality, Altitude, and Temperature for the inside Sensor
    *        at the top right of the TFT Screen.
    *       TODO: Convert from Imperial (F) to Metric (C).
    ***************************************************************************************************************/
    void drawPrintInsideTempPresHum(uint16_t xPos, uint16_t yPos, float Temperature, float Baro_Pressure, float Relative_Humidity, float Gas_Sensor, float Altitude)
        {
            clearTFTSensorData(xPos, yPos, XRIGHT - xPos, ( yPos + (Ysize * 5) ) );

            tft.setCursor (xPos, yPos);  // Set the cursor to the first printing position on TFT.
            
            tft.print(F("Temp: "));  // Print Temp: on TFT with trailing space.
            tft.print(Temperature, 2);  // Print the temperature with two decimal places.
            tft.print(F(" deg F"));  // Tack on degrees F to the line.
            
            #if defined(DEBUG_LOOP_BME680_OUTPUT)
                Serial.print("Temperature: ");
                Serial.print(Temperature, 2);
                Serial.println(" Deg F");
            #endif

            tft.setCursor (xPos, yPos + (Ysize));
            tft.print(F("Pres: "));  // Print Pres: on TFT with trailing space.
            tft.print(Baro_Pressure, 2);  // Print the Baro Pressure with two decimal places.
            tft.print(F(" InHg"));  // Tack on InHg (Inches of Mercury).

            #if defined(DEBUG_LOOP_BME680_OUTPUT)
                Serial.print("Pressure: ");
                Serial.print(Baro_Pressure, 2);
                Serial.println(" InHg");
            #endif
            
            tft.setCursor(xPos, yPos + (Ysize * 2));
            tft.print(F("Hum: "));  //Print Hum: on TFT with trailing space.
            tft.print(Relative_Humidity, 2);  // Print the Relative Humidity with two decimal places.
            tft.print(F(" %"));  // Tack on the percent sign.

            #if defined(DEBUG_LOOP_BME680_OUTPUT)
                Serial.print("Humidity: ");
                Serial.print(Relative_Humidity, 2);
                Serial.println(" %");
            #endif
            
            tft.setCursor(xPos, yPos + (Ysize * 3));
            tft.print(F("Gas: "));  // Print Gas: on TFT with trailing space.
            tft.print(Gas_Sensor, 1);  // Print the Gas Sensor Reading in KOhms with one decimal place.
            tft.print(F(" KOhms"));  // Tack on the KOhms.

            #if defined(DEBUG_LOOP_BME680_OUTPUT)
                Serial.print("Gas: ");
                Serial.print(Gas_Sensor, 2);
                Serial.println(" KOhms");
            #endif
                
            tft.setCursor(xPos, yPos + (Ysize * 4));
            tft.print(F("Alt: "));  // Print Alt: on TFT with trailing space.
            tft.print(Altitude, 1);  // Print the Altitue in Feet with one decimal place.
            tft.print(F(" Ft"));  // Tack on the Ft.

            #if defined(DEBUG_LOOP_BME680_OUTPUT)
                Serial.print("Altitude: ");
                Serial.print(Altitude, 2);
                Serial.println(" Feet\n");
            #endif
        }


    /*****************************************************************************************
    * /// @brief      This converts a pressure measurement into a height in meters
    * /// @details    The corrected sea-level pressure can be passed into the function if it is known,
    * ///               otherwise the standard atmospheric pressure of 1013.25hPa is used (see
    * ///               https://en.wikipedia.org/wiki/Atmospheric_pressure) for details.
    * /// @param[in]  press    Pressure reading from BME680
    * /// @param[in]  seaLevel Sea-Level pressure in millibars
    * /// @return     floating point altitude in meters.
    *******************************************************************************************/
    float altitude(const int32_t press, const float seaLevel)
        {
            #if defined(DEBUG_BME680_GET_SENSOR_DATA)
                Serial.println("This is the altitude Sub...");
                Serial.printf(" - These are the data input to this sub, pressure: %d, seaLevel: %f\n", press, seaLevel)
            #endif

            static float Altitude = 44330.0 * (1.0 - pow(((float)press / 100.0) / seaLevel, 0.1903));  // Convert into meters.
            
            #if defined(DEBUG_BME680_GET_SENSOR_DATA)
                Serial.printf(" - This is the calculated value for Altitude in Meters: %f", Altitude)
            #endif

            return (Altitude);
        }  // of method altitude()


    /*******************************************************************************************************************
    * /// @brief
    * /// This function gets the sensor data from the BME680 Temperature, Barometric Pressure, and Relative Humidity Sensor.
    * /// Pressure is returned in the SI units of Pascals. 100 Pascals = 1 hPa = 1 millibar. Often times barometric pressure
    * /// is reported in millibar or inches-mercury. For future reference 1 pascal =0.000295333727 inches of mercury, or
    * /// 1 inch Hg = 3386.39 Pascal. So if you take the pascal value of say 100734 and divide by 3389.39 you'll get 29.72
    * /// inches-Hg.
    *
    * /// @details
    * /// WHEN MEASURING TEMPERATURES TWO DECIMAL PLACES IS MORE THAN ADEQUATE FOR MOST PURPOSES.
    *
    * /// It uses this formula to round to the nearest 2 decimal places:
    * ///   float nearest = roundf(val * 100) / 100;  // Result: 37.78
    *
    * /// These other formulas round to 2 decimal places down:
    * ///   float rounded_down = floorf(val * 100) / 100;  // Result: 37.77
    *
    * /// And round to 2 decimal places up:
    * ///   float rounded_up = ceilf(val * 100) / 100;  // Result: 37.78
    *******************************************************************************************************************/
    void getBME680SensorData(void)
        {
            int32_t tempReadTemperature, tempReadhumidity, tempReadPressure, gasReadResitance;
            float Temp;

            //Start with temperature, as that data is needed for accurate compensation.
            //Reading the temperature updates the compensators of the other functions
            //in the background.
            #if defined(DEBUG_BME680_GET_SENSOR_DATA)
                Serial.println(F("\nThis is the BME680 getSensorData function."));
            #endif
            
            BME680Sensor.getSensorData(tempReadTemperature, tempReadhumidity, tempReadPressure, gasReadResitance, true);
            
            #if defined(DEBUG_BME680_GET_SENSOR_DATA)
                Serial.println("This is the Raw data from the BME680: ");
                Serial.printf(" - Temperature = %d\n", tempReadTemperature);
                Serial.printf(" - Humidity = %d\n", tempReadhumidity);
                Serial.printf(" - Pressure = %d\n", tempReadPressure);
                Serial.printf(" - Gas Read Resistance = %d\n", gasReadResitance);
            #endif
            
            Temp = ( ( (float)tempReadTemperature ) / 100 );  // Read in °C, convert from int32_t to float, adjust by 2 decimal places, and place in Temp.

            #if defined(DEBUG_BME680_GET_SENSOR_DATA)
                Serial.print(" - This is the Temperture converted to float: ");
                Serial.println(Temp,2);
            #endif

            SensorStruct.BME680TemperatureC = ( ceilf( Temp * 100 ) / 100 );  // Rounded-up to nearest 2 decimal places.  
            #if defined(DEBUG_BME680_GET_SENSOR_DATA)
                Serial.print(" - This is the (uncalibrated) Temperature in °C Rounded-up to nearest 2 Decimal Places: ");
                Serial.println(SensorStruct.BME680TemperatureC,2);
            #endif

            Temp = ( ( Temp * 1.8 ) + 32 );  // Convert °C to °F. 
            SensorStruct.BME680TemperatureF = ( ceilf(Temp * 100) / 100 );  // Rounded-up to nearest 2 decimal places.
            #if defined(DEBUG_BME680_GET_SENSOR_DATA)
                Serial.print(" - This is the (uncalibrated) Temperature in °F Rounde-up to nearest 2 decimal places: ");
                Serial.println(SensorStruct.BME680TemperatureF,2);
            #endif
            
            SensorStruct.BME680Baro_Pressure = ( ( ( (float)tempReadPressure ) ) / 3389.39);  // Convert from Pascals to InHg.
            #if defined(DEBUG_BME680_GET_SENSOR_DATA)
                Serial.print(" - This is the (unadjusted) Barometric Pressure Converted to InHg: ");
                Serial.println(BME680SensorStruct.Baro_Pressure,2);
            #endif
            
            SensorStruct.BME680Relative_Humidity = ( ( (float)tempReadhumidity ) / 1000 );
            #if defined(DEBUG_BME680_GET_SENSOR_DATA)
                Serial.print(" - This is the (unadjusted) Relative Humidity in Percent: ");
                Serial.println(SensorStruct.BME680Relative_Humidity,2);
            #endif
            
            SensorStruct.BME680gasSensor = ( (float)( gasReadResitance / 1000 ) );  // Change to Kohms.
            #if defined(DEBUG_BME680_GET_SENSOR_DATA)
                Serial.print(" - This is the (unadjusted) Gas Sensor reading in KOhms: ");
                Serial.println(SensorStruct.BME680gasSensor,2);
            #endif

            SensorStruct.BME680altitude = ( (altitude(tempReadPressure, seaLevel) * 3.281F ));  // Convert altitude from meters to Feet.

            #if defined(DEBUG_BME680_GET_SENSOR_DATA)
                Serial.print(" - This is the Baro Pressure converted to Altitude in Feet: ");
                Serial.println(SensorStruct.BME680altitude,2);
            #endif

            SensorStruct.BME680DataValid = true;  // Set the data valid flag (Producer).

            #if defined(DEBUG_BME680_GET_SENSOR_DATA)
                Serial.println(" - Set Data Valid to true...\n");
            #endif
        }
#endif


/*******************************************************************************************************************************************
*  This sub changes the Daylight Savings Time.
*    Needs:
*       Nothing
*   Returns:
*       Pass = true.
*       fail = false.
******************************************************************************************************************************************/
bool changeDaylightSavings(void)
    {
        return true;
    }


/*******************************************************************************************************************************************
*  This sub prints the error status of the FT5316 Touch Panel system.
*    Needs:
*       FT5xx6_Status_typeDef Enumerator    =  status.
*   Returns:
*       Nothing.
 ******************************************************************************************************************************************/
void statusDecoder( FT5xx6_Status_TypeDef status)
    {
        switch(status)
            {
                case FT5xx6_Status_Nominal :            Serial.println("Nominal");             break;
                case FT5xx6_Status_Error :              Serial.println("Error");               break;
                case FT5xx6_Status_Not_Enough_Core :    Serial.println("Not Enough Core");     break;
                default : Serial.println("Unknown status");      break;
            }
    }


/*******************************************************************************************************************************************
*  This sub prints the record of touches the touch panel found after being touched.
*    Needs:
*       FT5xx6_TouchRecord_TypeDef Struct = precord.
*   Returns:
*       Nothing.
 ******************************************************************************************************************************************/
void printTouchRecord(FT5xx6_TouchRecord_TypeDef precord)
    {
        
        Serial.printf(" -- Touch record info - Timestamp: %d : Number of touches: %d ; Gesture: %d\n", precord.timestamp, precord.numTouches, precord.gesture);
  
        if(precord.numTouches > 0)
            {
                Serial.printf(" -- Touch 1, x: %d , y: %d \n", ( 1023 - precord.t1x), (599 - precord.t1y) );  // Reversing the x and y because the TFT is in Landscape mode.
                /*
                Serial.print("Touch "); 
                Serial.print(1); 
                Serial.print(", x: ");
                Serial.print(precord.t1x);
                Serial.print(", y: ");
                Serial.print(precord.t1y);
                Serial.print(" : ");
                */
            }

        if(precord.numTouches > 1)
            {
                Serial.printf(" -- Touch 2, x: %d , y: %d \n", ( 1023 - precord.t1x), (599 - precord.t1y) );  // Reversing the x and y because the TFT is in Landscape mode.
                /*
                Serial.print("Touch "); 
                Serial.print(2); 
                Serial.print(", x: ");
                Serial.print(precord.t2x);
                Serial.print(", y: ");
                Serial.print(precord.t2y);
                Serial.print(" : ");
                */
            }

        if(precord.numTouches > 2)
            {
                Serial.printf(" -- Touch 3, x: %d , y: %d \n", ( 1023 - precord.t1x), (599 - precord.t1y) );  // Reversing the x and y because the TFT is in Landscape mode.
                /*
                Serial.print("Touch "); 
                Serial.print(3); 
                Serial.print(", x: ");
                Serial.print(precord.t3x);
                Serial.print(", y: ");
                Serial.print(precord.t3y);
                Serial.print(" : ");
                */
            }

        if(precord.numTouches > 3)
            {
                Serial.printf(" -- Touch 4, x: %d , y: %d \n", ( 1023 - precord.t1x), (599 - precord.t1y) );
                /*
                Serial.print("Touch "); 
                Serial.print(4); 
                Serial.print(", x: ");
                Serial.print(precord.t4x);
                Serial.print(", y: ");
                Serial.print(precord.t4y);
                Serial.print(" : ");
                */
            }

        if(precord.numTouches > 4)
            {
                Serial.printf(" -- Touch 5, x: %d , y: %d \n", ( 1023 - precord.t1x), (599 - precord.t1y) );  // Reversing the x and y because the TFT is in Landscape mode.
                /*
                Serial.print("Touch "); 
                Serial.print(5); 
                Serial.print(", x: ");
                Serial.print(precord.t5x);
                Serial.print(", y: ");
                Serial.print(precord.t5y);
                Serial.print(" : ");
                */
            }

        //Serial.println();
        Serial.print(" -- This is the Status from the Touch System: ");
        statusDecoder(touchPanel.useBuffer(TPBUFFER_LENGTH)); // Calling with only buffer length will attempt to dynamically allocate the buffer - beware lack of memory!
        Serial.println();
  
    }


/*******************************************************************************************************************
*  This function waits up to 8 seconds for another touch from the TFT touch screen.
*
* Needs:
*   Nothing
* Returns:
*   Boolean:
*       true if another touch was found.
*       false if no touch after 8 seconds ellapsed.
*******************************************************************************************************************/
bool waitForAnotherTouch(void)
{
    bool anotherTouchFound = false;
    unsigned long currentMillis = 0;
    
    #if defined(DEBUG_WAIT_FOR_ANOTHER_TOUCH_SUB)
        Serial.println(F("\n --- This is the waitForAnotherTouch Sub"));
    #endif

    TPtouched = false;  // Start with the TFT Capacitive touch panel "TPtouched" flag false.
    
    currentMillis = millis();

    while ( ( (millis() - currentMillis) <= 8000) )  // Wait for 8 seconds for another touch, otherwise return with error.
        {
            if (TPtouched == true)
                {
                    #if defined(DEBUG_WAIT_FOR_ANOTHER_TOUCH_SUB)
                        Serial.println(F("\n --- TPtouched is true..."));
                    #endif

                    TPtouched = false;  // Reset the TFT Capacitive touch panel "TPtouched" flag.
                    if(touchPanel.newData == true )  // The additional conditional keeps execution time a lot lower (because the .update() method uses a lot of I2C and computation time)
                        {
                            #if defined(DEBUG_WAIT_FOR_ANOTHER_TOUCH_SUB)
                                Serial.println(" --- touchPanel.newData is true...");
                            #endif
                            touchPanel.update();

                            /*
                            typedef struct touchRecord
                                {
                                    uint8_t numTouches;
                                    int16_t t1x;
                                    int16_t t1y;
                                    int16_t t2x;
                                    int16_t t2y;
                                    int16_t t3x;
                                    int16_t t3y;
                                    int16_t t4x;
                                    int16_t t4y;
                                    int16_t t5x;
                                    int16_t t5y;
                                    FT5xx6_Gestures_TypeDef gesture;
                                    uint32_t timestamp;
                                }FT5xx6_TouchRecord_TypeDef;
                            */
                            if (touchPanel.newTouch == true)
                                {
                                    #if defined(DEBUG_WAIT_FOR_ANOTHER_TOUCH_SUB)
                                        Serial.println(" --- touchPanel.newTouch is true...");
                                    #endif
                                    touchData = touchPanel.read();  // This class call fills the touchRecord Struct with the data of the touch.
                                    
                                    anotherTouchFound = true;

                                    #if defined(DEBUG_WAIT_FOR_ANOTHER_TOUCH_SUB)
                                        printTouchRecord(touchData);  // Prints the Touch info to the Serial Monitor.
                                    #endif

                                    //touchPanel.clearBuffer();
                                    break;
                                }
                           
                            
                                
                        }
                    #if defined(DEBUG_WAIT_FOR_ANOTHER_TOUCH_SUB)
                        Serial.printf(" --- touchPanel.newData is %d, and touchPanel.newTouch is %d...", touchPanel.newData, touchPanel.newTouch);
                    #endif
                }
            delay(20);  // Wait 20 milliseconds.
        }

    if (anotherTouchFound == true)
        {
            #if defined(DEBUG_WAIT_FOR_ANOTHER_TOUCH_SUB)
                Serial.println(F(" ---Caught another touch..."));
            #endif
            anotherTouchFound = false;
            delay(300);  // Wait 200 milliseconds.
            return true;  // Found another touch.
        }

    if ( (millis() - currentMillis) > 8000)
        {
            #if defined(DEBUG_WAIT_FOR_ANOTHER_TOUCH_SUB)
                Serial.println(F(" --- Waited 8 seconds and found no touch..."));
            #endif

            anotherTouchFound = false;
            return false;
        }
    return false;
}


/*******************************************************************************************************************
*   This function senses a touch on the 14 button Numeric Keypad on the TFT in order to input the number from the
*   TFT screen.
*   
*   This is the contents of the touch Record recieved from the touch Panel.
*    typedef struct touchRecord
*        {
*            uint8_t numTouches;
*            int16_t t1x;
*            int16_t t1y;
*            int16_t t2x;
*            int16_t t2y;
*            int16_t t3x;
*            int16_t t3y;
*            int16_t t4x;
*            int16_t t4y;
*            int16_t t5x;
*            int16_t t5y;
*            FT5xx6_Gestures_TypeDef gesture;
*            uint32_t timestamp;
*        }FT5xx6_TouchRecord_TypeDef;
*
*   __________________
*  | 8 | 9 | - | C |
*   ------------------
*  | 4 | 5 | 6 | 7 |
*   ------------------
*  | 0 | 1 | 2 | 3 |
*   ------------------
*  | Enter  |  .   |
*   ------------------
* There are 4 rows of 4 columns of Buttons.
*
* Needs:
*   Nothing
* Returns:
*   uint8_t:
*       The name of the button touched.
*******************************************************************************************************************/
uint8_t numericKeypad(void)
{
    TouchScreenPoints_t postionsJustTouched;
    postionsJustTouched.xPosition = 0;
    postionsJustTouched.yPosition = 0;
    
    #if defined(DEBUG_SUB_NUMERIC_KEYPAD)
        Serial.println(F("\n --- This is the numericKeypad Sub..."));
    #endif

    if (waitForAnotherTouch() == true)  //  Wait for Another touch returns true if touch was found otherwise false.
        {
            // Get the x and y  position of the touch.
            postionsJustTouched.xPosition = (1023 - touchData.t1x);  // Transposing x and y because the TFT is in Landscape mode.
            postionsJustTouched.yPosition = (599 - touchData.t1y);  // Transposing x and y because the TFT is in Landscape mode.

            // This is the first box from the left on top row.
            if ( Button8.OnTouch(postionsJustTouched) == ON_RNDRECT )
                {
                    #if defined(DEBUG_SUB_NUMERIC_KEYPAD)
                        Serial.println(F(" --- We have a hit inside the 8 box..."));
                    #endif
            
                    return EIGHT_BUTTON;
                }
        
            // This is the second box from the left on the top row.
            else if ( Button9.OnTouch(postionsJustTouched) == ON_RNDRECT )
                {
                    #if defined(DEBUG_SUB_NUMERIC_KEYPAD)
                        Serial.println(F(" --- We have a hit inside the 9 box..."));
                    #endif
            
                    return NINE_BUTTON;
                }
        
            // This is the third box from the left on the top row.
            else if ( ButtonMinusSign.OnTouch(postionsJustTouched) == ON_RNDRECT )
                {
                    #if defined(DEBUG_SUB_NUMERIC_KEYPAD)
                        Serial.println(F(" --- We have a hit inside the - box..."));
                    #endif
                
                    return MINUS_SIGN_BUTTON;
                }
            
            // This is the forth box from the left on the top row.
            else if ( ButtonC.OnTouch(postionsJustTouched) == ON_RNDRECT )
                {
                    #if defined(DEBUG_SUB_NUMERIC_KEYPAD)
                        Serial.println(F(" --- We have a hit inside the C box..."));
                    #endif
            
                    return CLEAR_BUTTON;
                }
        
            // This is the first box from the left on the second row.
            else if ( Button4.OnTouch(postionsJustTouched) == ON_RNDRECT )
                {
                    #if defined(DEBUG_SUB_NUMERIC_KEYPAD)
                        Serial.println(F(" --- We have a hit inside the 4 box..."));
                    #endif
            
                    return FOUR_BUTTON;
                }
            // This is the second box from the left on the second row.
            else if ( Button5.OnTouch(postionsJustTouched) == ON_RNDRECT )
                {
                    #if defined(DEBUG_SUB_NUMERIC_KEYPAD)
                        Serial.println(F(" --- We have a hit inside the 5 box..."));
                    #endif
            
                    return FIVE_BUTTON;
                }
        
            // This is the third box from the left on the second row.
            else if ( Button6.OnTouch(postionsJustTouched) == ON_RNDRECT )
                {
                    #if defined(DEBUG_SUB_NUMERIC_KEYPAD)
                        Serial.println(F(" ---  We have a hit inside the 6 box..."));
                    #endif
            
                    return SIX_BUTTON;
                }
        
            // This is the forth box from the left on the second row.
            else if ( Button7.OnTouch(postionsJustTouched) == ON_RNDRECT )
                {
                    #if defined(DEBUG_SUB_NUMERIC_KEYPAD)
                        Serial.println(F(" --- We have a hit inside the 7 box..."));
                    #endif
            
                    return SEVEN_BUTTON;
                }
        
            // This is the first box from the left on the third row.
            else if ( Button0.OnTouch(postionsJustTouched) == ON_RNDRECT )
                {
                    #if defined(DEBUG_SUB_NUMERIC_KEYPAD)
                        Serial.println(F(" --- We have a hit inside the 0 box..."));
                    #endif
            
                    return ZERO_BUTTON;
                }
        
            // This is the second box from the left on the third row.
            else if ( Button1.OnTouch(postionsJustTouched) == ON_RNDRECT )
                {
                    #if defined(DEBUG_SUB_NUMERIC_KEYPAD)
                        Serial.println(F(" --- We have a hit inside the 1 box..."));
                    #endif
            
                    return ONE_BUTTON;
                }
        
            // This is the third box from the left on the third row.
            else if ( Button2.OnTouch(postionsJustTouched) == ON_RNDRECT )
                {
                    #if defined(DEBUG_SUB_NUMERIC_KEYPAD)
                        Serial.println(F(" --- We have a hit inside the 2 box..."));
                    #endif
            
                    return TWO_BUTTON;
                }
            // This is the forth box from the left on the third row.
            else if ( Button3.OnTouch(postionsJustTouched) == ON_RNDRECT )
                {
                    #if defined(DEBUG_SUB_NUMERIC_KEYPAD)
                        Serial.println(F(" --- We have a hit inside the 3 box..."));
                    #endif
            
                    return THREE_BUTTON;
                }
            
            // This is the first box from the left on the forth row.
            else if ( ButtonDecimalPoint.OnTouch(postionsJustTouched) == ON_RNDRECT )
                {
                    #if defined(DEBUG_SUB_NUMERIC_KEYPAD)
                        Serial.println(F(" --- We have a hit inside the decimal point box..."));
                    #endif
                
                    return DECIMALPNT_BUTTON;
                }
            
            // This is the second box from the left on the forth row.
            else if ( ButtonEnter.OnTouch(postionsJustTouched) == ON_RNDRECT )
                {
                    #if defined(DEBUG_SUB_NUMERIC_KEYPAD)
                        Serial.println(F(" --- We have a hit inside the Enter box..."));
                    #endif
            
                    return ENTER_BUTTON;
                }
            else
                {
                    return NO_BUTTON;
                }
        }
    else
        {
            #if defined(DEBUG_SUB_NUMERIC_KEYPAD)
                Serial.println(F(" --- Waited 8 seconds and found no touch."));
            #endif
            return NO_BUTTON;
        }
}


/*******************************************************************************************************************
*   This function prints the text sent to it in the Keypad Message Box.  Max amount of Text is 22 Characters.
* Needs:
*   text
* Returns:
*   Nothing
*******************************************************************************************************************/
void tftPrintKeypadMessage(char * Message)
{
    TouchScreenPoints_t MessageRndRectLocation;
    
    #if defined(DEBUG_SUB_TFT_PRINT_KEYPAD_MESSAGE)
        Serial.println(F("\n --- This is the tftPrintKeypadMessage Sub"));
        #endif
    
    MessageRndRectLocation = ButtonMessage.getPosition();  // Get the location of the keypad Message box on the tft.
    
    ButtonMessage.draw();  // This Clears the Message Button of any data located inside.
    
    tft.setTextColor(RED, WHITE);  //set text color & backgroud color.
    tft.setFontSize(1);
    
    tft.setCursor( ( MessageRndRectLocation.xPosition + Xsize ), ( MessageRndRectLocation.yPosition + ( Ysize / 2 ) ) );
    tft.print(Message);  // Print the text sent to the TFT numeric keypad Message box.
    
    
    tft.setTextColor(WHITE);  // Return the text color & backgroud color (Transparent) to there default.
    tft.setFontSize(1);  // Return the text size to the default.
    
    #if defined(DEBUG_SUB_TFT_PRINT_KEYPAD_MESSAGE)
        Serial.print(F(" --- This is the Message sent to the Keypad Message Box:"));
        Serial.println(Message);
        Serial.println(F(""));
    #endif
}


/*******************************************************************************************************************
*   This function prints the number on the TFT screen from the keypad inputs.
* Needs:
*   float:
*       Answer = The number typed into the TFT numeric keypad.
* Returns:
*   Nothing
*******************************************************************************************************************/
void tftPrintKeypadAnswer(float Answer)
{
    TouchScreenPoints_t answerRndRectLocation;
    
    #if defined(DEBUG_SUB_TFT_PRINT_KEYPAD_ANSWER)
        Serial.println(F("\n --- This is the tftPrintKeypadAnswer Sub"));
        #endif
    
    answerRndRectLocation = ButtonAnswer.getPosition();  // Get the location of the keypad answer box on the tft.
    
    ButtonAnswer.draw();  // This Clears the Answer Button of any data located inside.
    
    tft.setTextColor(RED, WHITE);  //set text color & backgroud color.
    tft.setFontSize(1);
    
    tft.setCursor( ( answerRndRectLocation.xPosition + Xsize ), ( answerRndRectLocation.yPosition + ( Ysize / 2 ) ) );
    tft.print(Answer, 3);  // Print the number typed into the TFT numeric keypad.
    
    
    tft.setTextColor(WHITE);  // Return the text color & backgroud color (Transparent) to there default.
    tft.setFontSize(1);  // Return the text size to the default.
    
    #if defined(DEBUG_SUB_TFT_PRINT_KEYPAD_ANSWER)
        Serial.print(F(" --- This is the Answer:"));
        Serial.println(Answer, 3);
        Serial.println(F(""));
    #endif
}


/*******************************************************************************************************************
 *                   This function Destroys all Objects created by the Get Number From Numeric Keypad.
 * 
 * Needs:
 *   Nothing
 * Returns:
 *   Nothing
 *******************************************************************************************************************/
void removeGetNumberFromNumericKeypadObjects(void)
    {
        /// Remove all button objects before returning.

        #if defined(DEBUG_SUB_REMOVE_GET_NUMBER_FROM_NUMERIC_KEYPAD_OBJECTS)
            Serial.println(F("\n --- This is the remove Get Number From Numeric Keypad Objects Sub. It removes the objects created in the get Number From Numberic Keypad sub..."));
        #endif

        ButtonMessage.~RndRectangle();
        Button8.~SelectableShapeButton();
        Button9.~SelectableShapeButton();
        ButtonMinusSign.~SelectableShapeButton();
        ButtonC.~SelectableShapeButton();
        Button4.~SelectableShapeButton();
        Button5.~SelectableShapeButton();
        Button6.~SelectableShapeButton();
        Button7.~SelectableShapeButton();
        Button0.~SelectableShapeButton();
        Button1.~SelectableShapeButton();
        Button2.~SelectableShapeButton();
        Button3.~SelectableShapeButton();
        ButtonEnter.~SelectableShapeButton();
        ButtonDecimalPoint.~SelectableShapeButton();
        ButtonAnswer.~RndRectangle();  // This Rounded Rectangle has no text, this is where the answer will be printed.
        #if defined(DEBUG_SUB_REMOVE_GET_NUMBER_FROM_NUMERIC_KEYPAD_OBJECTS)
            Serial.println(F(" --- Finished removing the Button Box objects..."));
        #endif
    }


/*******************************************************************************************************************
*  This function creates a 14 button Numeric Keypad on the TFT in order to input a number from the TFT screen.
*  And then returns the number entered thru the on screen Numeric Keypad to the caller.
*   __________________
*  | 8 | 9 | - | C |
*   ------------------
*  | 4 | 5 | 6 | 7 |
*   ------------------
*  | 0 | 1 | 2 | 3 |
*   ------------------
*  | Enter  |  .   |
*   ------------------
* There are 4 rows of 4 columns of Buttons.
* Needs:
*   Nothing
*
*   boolean:
*       pass(true).
*       fail(false).
*******************************************************************************************************************/
bool getNumberFromNumericKeypad(char * Message)
    {
        uint8_t keyPressed = NO_BUTTON;
        float tempNumber1 = 0, tempNumber2 = 0;
        uint8_t numberOfDecimalPoints = 0;
        bool NegativeNumber = false;
        
        #if defined(DEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPAD)
            Serial.println(F("\n --- This is the getNumberFromNumericKeypad Sub. It draws a 14 button Numeric Keypad with Answer Box on the TFT screen."));
        #endif

        #if defined(DEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPAD)
            Serial.print(F(" --- This is the getNumberFromNumericKeypad Sub. This is the Message passed: "));
            Serial.println(Message);
            Serial.println(F(" --- Now clearing the TFT Screen..."));
        #endif

        tft.fillScreen(BLACK);  // Clear the tft screen.
        

        /// Put up the 15 button Numeric Keypad on the TFT Screen.
        ButtonMessage.draw();
        Button8.draw();
        Button9.draw();
        ButtonMinusSign.draw();
        ButtonC.draw();
        Button4.draw();
        Button5.draw();
        Button6.draw();
        Button7.draw();
        Button0.draw();
        Button1.draw();
        Button2.draw();
        Button3.draw();
        ButtonEnter.draw();
        ButtonDecimalPoint.draw();
        ButtonAnswer.draw();  // This Rounded Rectangle has no text, this is where the answer will be printed.

        #if defined(DEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPAD)
            Serial.println(F(" --- This is the getNumberFromNumericKeypad Sub. Their should be 14 boxes on the screen with text in them..."));
        #endif

        tftPrintKeypadMessage(Message);
        
        do
            {
                keyPressed = numericKeypad();  // This function returns the key pressed.
                switch (keyPressed)
                    {
                        case ZERO_BUTTON ... NINE_BUTTON:
                            #if defined(DEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPAD)
                                Serial.print(F(" --- This is the getNumberFromNumericKeypad Sub. This is the BUTTON pressed: "));
                                Serial.println(keyPressed);
                            #endif
                            
                            tempNumber1 = ( ( tempNumber1 * 10 ) + keyPressed );  // Shift previous number left (multiply by 10) and add new number.
                            tftPrintKeypadAnswer(tempNumber1);
                            
                            #if defined(DEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPAD)
                                Serial.print(F(" --- This is the getNumberFromNumericKeypad Sub. Found a number between 0 & 9, This is the number entered: "));
                                Serial.println(tempNumber1, 3);
                            #endif
                            
                            break;
                            
                        case MINUS_SIGN_BUTTON:
                            #if defined(DEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPAD)
                                Serial.print(F(" --- This is the getNumberFromNumericKeypad Sub. The Minus Sign was pressed, Now setting the Negative Number Flag."));
                            #endif
                            if (NegativeNumber == true)
                                {
                                    NegativeNumber = false;
                                }
                            else
                                {
                                    NegativeNumber = true;
                                }
                            
                            break;
                            
                        case DECIMALPNT_BUTTON:
                            #if defined(DEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPAD)
                                Serial.print(F(" --- This is the getNumberFromNumericKeypad Sub. The DECIMAL POINT BUTTON was pressed, getting the numbers less than 1...\n"));
                            #endif
                            numberOfDecimalPoints = 1;
                            do
                                {
                                    keyPressed = numericKeypad();  // This function returns the key pressed.
                                    switch (keyPressed)
                                        {
                                            case ZERO_BUTTON:
                                                #if defined(DEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPAD)
                                                    Serial.print(F(" --- This is the getNumberFromNumericKeypad Sub. This is the BUTTON pressed: "));
                                                    Serial.println(keyPressed);
                                                #endif
                                                tempNumber2 = ( tempNumber2 + (keyPressed * ( powf(10 , -numberOfDecimalPoints) ) ) );  // Shift previous number right (divide by 10).
                                                tftPrintKeypadAnswer((float)(tempNumber2 + tempNumber1));
                                                
                                                #if defined(DEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPAD)
                                                    Serial.print(F(" --- This is the getNumberFromNumericKeypad Sub. Found a number 0, This is the number entered: "));
                                                    Serial.println(tempNumber2, 3);
                                                #endif
                                                break;
                                                
                                            case ONE_BUTTON ... NINE_BUTTON:
                                                tempNumber2 = ( tempNumber2 + (keyPressed * ( powf(10 , -numberOfDecimalPoints) ) ) );  // Shift previous number right (divide by 10) and add new number.
                                                tftPrintKeypadAnswer((float)( tempNumber2 + tempNumber1 ) );
                                            
                                                #if defined(DEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPAD)
                                                    Serial.print(F(" --- This is the getNumberFromNumericKeypad Sub. This is the BUTTON pressed: "));
                                                    Serial.println(keyPressed);
                                                    Serial.print(F(" --- This is the getNumberFromNumericKeypad Sub. This is the numberOfDecimalPoints number: "));
                                                    Serial.println(numberOfDecimalPoints);
                                                    Serial.print(F(" --- This is the getNumberFromNumericKeypad Sub. This is the results of the powf function: "));
                                                    Serial.println( ( keyPressed * ( powf(10 , -numberOfDecimalPoints) ) ),3);
                                                    Serial.print(F(" --- This is the getNumberFromNumericKeypad Sub. This is the tempNumber2: "));
                                                    Serial.println(tempNumber2, 3);
                                                #endif
                                                break;
                                            
                                            default:
                                                break;
                                        }
                                    numberOfDecimalPoints++;
                                }
                            while ( ( keyPressed != ENTER_BUTTON ) && ( keyPressed != NO_BUTTON ) && ( keyPressed != CLEAR_BUTTON ) && ( keyPressed != DECIMALPNT_BUTTON ) && ( keyPressed != MINUS_SIGN_BUTTON )  );
                            
                            if (keyPressed == ENTER_BUTTON)
                                {
                                    if (NegativeNumber == true)
                                        {
                                            numberEnteredFromKeypad = ( (tempNumber1 + tempNumber2) * (-1) );
                                            tftPrintKeypadAnswer(numberEnteredFromKeypad);
                                            #if defined(DEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPAD)
                                                Serial.print(F(" --- This is the getNumberFromNumericKeypad Sub. Return the number entered into the keypad: "));
                                                Serial.println( (numberEnteredFromKeypad), 3 );
                                                Serial.println(F(""));
                                            #endif
                                        }
                                    else
                                        {
                                            numberEnteredFromKeypad = (tempNumber1 + tempNumber2);
                                            tftPrintKeypadAnswer(numberEnteredFromKeypad);
                                            #if defined(DEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPAD)
                                                Serial.print(F(" --- This is the getNumberFromNumericKeypad Sub. Return the number entered into the keypad: "));
                                                Serial.println( (numberEnteredFromKeypad), 3 );
                                                Serial.println(F(""));
                                            #endif
                                        }

                                    /// Remove all button objects before returning.
                                    removeGetNumberFromNumericKeypadObjects();
                                    return true;
                                }
                            else if ( keyPressed == NO_BUTTON )
                                {
                                    #if defined(DEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPAD)
                                        Serial.println(F(" --- This is the getNumberFromNumericKeypad Sub. Found NO_BUTTON, returning false or ERROR!\n"));
                                    #endif

                                    /// Remove all button objects before returning.
                                    removeGetNumberFromNumericKeypadObjects();
                                    return false;
                                }
                            else if ( keyPressed == CLEAR_BUTTON )
                                {
                                    #if defined(DEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPAD)
                                        Serial.println(F(" --- This is the getNumberFromNumericKeypad Sub. Found CLEAR_BUTTON inside the decimal routine..."));
                                    #endif
                                    tempNumber2 = 0;
                                    tftPrintKeypadAnswer((float)(tempNumber2 + tempNumber1));
                                }
                            else if ( keyPressed == DECIMALPNT_BUTTON )
                                {
                                    #if defined(DEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPAD)
                                        Serial.println(F(" --- This is the getNumberFromNumericKeypad Sub. Found DECIMALPNT_BUTTON, returning false or ERROR!\n"));
                                    #endif

                                    /// Remove all button objects before returning.
                                    removeGetNumberFromNumericKeypadObjects();
                                    return false;
                                }
                            else if ( keyPressed == MINUS_SIGN_BUTTON )
                                {
                                    #if defined(DEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPAD)
                                        Serial.println(F(" --- This is the getNumberFromNumericKeypad Sub. Found MINUS_SIGN_BUTTON!\n"));
                                    #endif
                                    NegativeNumber = true;
                                    if (NegativeNumber == true)
                                        {
                                            tftPrintKeypadAnswer( ((float)(tempNumber2 + tempNumber1)) * (-1) );
                                        }
                                    else
                                        {
                                            tftPrintKeypadAnswer((float)(tempNumber2 + tempNumber1));
                                        }
                                }
                            else
                                {
                                    #if defined(DEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPAD)
                                        Serial.println(F(" --- This is the getNumberFromNumericKeypad Sub. Found Underfined BUTTON or ERROR!\n"));
                                    #endif

                                    /// Remove all button objects before returning.
                                    removeGetNumberFromNumericKeypadObjects();

                                    return false;
                                }
                            break;
                    
                        case CLEAR_BUTTON:
                            tempNumber1 = 0;
                            tempNumber2 = 0;
                            tftPrintKeypadAnswer((float)(tempNumber2 + tempNumber1));
                            #if defined(DEBUDEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPADG38)
                                Serial.println(F(" --- This is the getNumberFromNumericKeypad Sub. Set Answer to Zero..."));
                            #endif
                            break;
                    
                        default:
                            break;
                            
                    }
            }
        while ( ( keyPressed != ENTER_BUTTON ) && ( keyPressed != NO_BUTTON ) );
        
        if (keyPressed == ENTER_BUTTON)
            {
                if (NegativeNumber == true)
                    {
                        numberEnteredFromKeypad = ( (tempNumber1 + tempNumber2) * (-1) );
                        tftPrintKeypadAnswer(numberEnteredFromKeypad);
                        #if defined(DEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPAD)
                            Serial.print(F(" --- This is the getNumberFromNumericKeypad Sub. Return the number entered into the keypad: "));
                            Serial.println( (numberEnteredFromKeypad), 3 );
                            Serial.println(F(""));
                        #endif
                    }
                else
                    {
                        numberEnteredFromKeypad = (tempNumber1 + tempNumber2);
                        tftPrintKeypadAnswer(numberEnteredFromKeypad);
                        #if defined(DEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPAD)
                            Serial.print(F(" --- This is the getNumberFromNumericKeypad Sub. Return the number entered into the keypad: "));
                            Serial.println( (numberEnteredFromKeypad), 3 );
                            Serial.println(F(""));
                        #endif
                    }
                
                /// Remove all button objects before returning.
                removeGetNumberFromNumericKeypadObjects();

                return true;
            }
        else if ( keyPressed == NO_BUTTON )
            {
                #if defined(DEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPAD)
                    Serial.println(F(" --- This is the getNumberFromNumericKeypad Sub. Found NO_BUTTON, returning false or ERROR!\n"));
                #endif

                /// Remove all button objects before returning.
                removeGetNumberFromNumericKeypadObjects();
                return false;
            }
        else
            {
                #if defined(DEBUG_SUB_GET_NUMBER_FROM_NUMERIC_KEYPAD)
                    Serial.println(F(" --- This is the getNumberFromNumericKeypad Sub. Found Undefined BUTTON or ERROR!\n"));
                #endif

                /// Remove all button objects before returning.
                removeGetNumberFromNumericKeypadObjects();
                return false;
            }
    }


/*******************************************************************************************************************
 *                   This function Destroys all Objects created by the Set Screen Preferences.
 * 
 * Needs:
 *   Nothing
 * Returns:
 *   Nothing
 *******************************************************************************************************************/
void removeSetScreenPreferencesObjects(void)
    {
        /// Remove all button objects before returning.

        #if defined(DEBUG_SUB_REMOVE_SET_SCREEN_PREFERENCES_OBJECTS)
            Serial.println(F("\n --- This is the remove Set Screen Preferences Objects Sub. It removes the objects created in the set Screen Preferences sub..."));
        #endif

        SetDimTime.~SelectableShapeButton();
        SetWakeupTime.~SelectableShapeButton();
        SetDaytimeBrightness.~SelectableShapeButton();
        SetNightimeBrightness.~SelectableShapeButton();

        #if defined(DEBUG_SUB_REMOVE_SET_SCREEN_PREFERENCES_OBJECTS)
            Serial.println(F(" --- Finished removing the Button Box objects..."));
        #endif
    }


/*******************************************************************************************************************
 *                   This function Sets the TFT Screen settings to your liking.
 *   It puts up 4 button boxes on the tft screen with the following titles:
 *      Set Night Time Dimming Time:            Sets the Time the TFT Screen Dims and Turns to Red.
 *      Set the Day Time Brightness:            Sets the Time the TFT Screen goes to Bright White.
 *      Set Day Time TFT Brightness level:      Sets the TFT Brightness level for Day Time Viewing.
 *      Set Night Time TFT Brightness level:    Sets the TFT Brightness level for Night Time Viewing.
 * ------------------------------- Sets the Temperature Offset Calibration -----------------------------------------
 * bool setTemperatureCalibrationOffset(void);
 *
 * Needs:
 *   Nothing
 * Returns:
 *   pass(true).
 *   fail(false).
 *******************************************************************************************************************/
bool setScreenPreferences(void)
    {
        char Message1[23] = "Set Nite Level Time";
        char Message2[23] = "Set Day Level Time";
        char Message3[23] = "Set Day Brightness Lvl";
        char Message4[23] = "Set Nite Brightnes Lvl";

        TouchScreenPoints_t postionsJustTouched;
        postionsJustTouched.xPosition = 0;
        postionsJustTouched.yPosition = 0;
        
        xPositionOfTouchedSpot = 0;
        yPositionOfTouchedSpot = 0;
        
        #if defined(DEBUG_SUB_SET_SCREEN_PREFERENCES)
            Serial.println(F("\n --- This is the setScreenPreferences Sub. It draws 4 Button boxes on the screen with text in them..."));
            Serial.println(F(" --- Now clearing the TFT Screen..."));
        #endif
        
        tft.fillScreen(BLACK);  // Clear the tft screen.
        
        SetDimTime.draw();
        SetWakeupTime.draw();
        SetDaytimeBrightness.draw();
        SetNightimeBrightness.draw();
        
        #if defined(DEBUG_SUB_SET_SCREEN_PREFERENCES)
            Serial.println(F(" --- This is the setScreenPreferences Sub. Their should be 4 boxes on the screen with text in them..."));
        #endif
        
        if (waitForAnotherTouch() == true)  //  Wait for Another touch returns true if touch was found otherwise false.
            {
                // Get the x and y  position of the touch.
                postionsJustTouched.xPosition = (1023 - touchData.t1x);  // Transposing x and y because the TFT is in Landscape mode.
                postionsJustTouched.yPosition = (599 - touchData.t1y);  // Transposing x and y because the TFT is in Landscape mode.

                // This is the first box on top from the left.
                if ( SetDimTime.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_SCREEN_PREFERENCES)
                            Serial.println(F(" --- SetScreenPreferences Section - We have a hit inside the Set Dim Time box, setting the Dim Time!"));
                        #endif
                        
                        if (getNumberFromNumericKeypad(Message1) == true)
                            {
                                #if defined(DEBUG_SUB_SET_SCREEN_PREFERENCES)
                                    Serial.print(F(" --- SetScreenPreferences function. This is the number from the numeric keypad: "));
                                    Serial.println(numberEnteredFromKeypad, 3);
                                    Serial.println(F(""));
                                #endif
                            
                                timeToDimTheScreen = (uint8_t)numberEnteredFromKeypad;
                                eepromMemory.write(SleepTimeEEPROMMemoryLocation, timeToDimTheScreen);  // First byte is the Sleep Time.

                                /// Remove all button objects before returning.
                                removeSetScreenPreferencesObjects();
                                return true;
                            }
                        else
                            {
                                #if defined(DEBUG_SUB_SET_SCREEN_PREFERENCES)
                                    Serial.print(F(" --- SetScreenPreferences function. The numeric keypad function produced an ERROR!\n"));
                                    Serial.println(numberEnteredFromKeypad, 3);
                                    Serial.println(F(""));
                                #endif
                            
                                /// Remove all button objects before returning.
                                removeSetScreenPreferencesObjects();
                                return false;
                            }
                    }
            
                // This is the second box on the top from the left.
                else if ( SetWakeupTime.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_SCREEN_PREFERENCES)
                            Serial.println(F(" --- SetScreenPreferences - We have a hit inside the Set Wakeup Time box, setting the TFT Wake up Time!"));
                        #endif
                        
                        if (getNumberFromNumericKeypad(Message2) == true)
                            {
                                #if defined(DEBUG_SUB_SET_SCREEN_PREFERENCES)
                                    Serial.print(F(" --- SetScreenPreferences function. This is the number from the numeric keypad to be sent to the Slave: "));
                                    Serial.println(numberEnteredFromKeypad, 3);
                                    Serial.println(F(""));
                                #endif
                            
                                TimeToWakeTheScreen = (uint8_t)numberEnteredFromKeypad;
                                eepromMemory.write(WakeTimeEEPROMMemoryLocation, TimeToWakeTheScreen);  // First byte is the Wake Time.

                                /// Remove all button objects before returning.
                                removeSetScreenPreferencesObjects();
                                return true;
                            }
                        else
                            {
                                #if defined(DEBUG_SUB_SET_SCREEN_PREFERENCES)
                                    Serial.print(F(" --- SetScreenPreferences function function. The numeric keypad function produced an ERROR!\n"));
                                    Serial.println(numberEnteredFromKeypad);
                                    Serial.println(F(""));
                                #endif
                            
                                /// Remove all button objects before returning.
                                removeSetScreenPreferencesObjects();
                                return false;
                            }

                    }
            
                // This is the first box from the left in the bottom row.
                else if ( SetDaytimeBrightness.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_SCREEN_PREFERENCES)
                            Serial.println(F(" --- SetScreenPreferences - We have a hit inside the Set Wakeup Time box, setting the TFT Daytime Brightness!"));
                        #endif
                        
                        if (getNumberFromNumericKeypad(Message3) == true)
                            {
                                #if defined(DEBUG_SUB_SET_SCREEN_PREFERENCES)
                                    Serial.print(F(" --- SetScreenPreferences function. This is the number from the numeric keypad to be stored in memory: "));
                                    Serial.println(numberEnteredFromKeypad);
                                    Serial.println(F(""));
                                #endif
                            
                                dayTimeScreenBrightness = (uint8_t)numberEnteredFromKeypad;
                                eepromMemory.write(DayTimeScreenIntensityEEPROMMemoryLocation, dayTimeScreenBrightness);  // First byte is the Day Time Screen Brightess.
                            
                                /// Remove all button objects before returning.
                                removeSetScreenPreferencesObjects();
                                return true;
                            }
                        else
                            {
                                #if defined(DEBUG_SUB_SET_SCREEN_PREFERENCES)
                                    Serial.print(F(" --- SetScreenPreferences function function. The numeric keypad function produced an ERROR!\n"));
                                    Serial.println(numberEnteredFromKeypad);
                                    Serial.println(F(""));
                                #endif
                            
                                /// Remove all button objects before returning.
                                removeSetScreenPreferencesObjects();
                                return false;
                            }
                    }
            
                // This is the second box from the left on the bottom row.
                else if ( SetNightimeBrightness.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_SCREEN_PREFERENCES)
                            Serial.println(F(" --- SetScreenPreferences - We have a hit inside the Set Night time brightness box, setting the TFT Night Time Brightness!"));
                        #endif

                        if (getNumberFromNumericKeypad(Message4) == true)
                            {
                                #if defined(DEBUG_SUB_SET_SCREEN_PREFERENCES)
                                    Serial.print(F(" --- SetScreenPreferences function. This is the number from the numeric keypad to be sent to memory: "));
                                    Serial.println(numberEnteredFromKeypad);
                                    Serial.println(F(""));
                                #endif
                            
                                nightTimeScreenBrightness = (uint8_t)numberEnteredFromKeypad;
                                eepromMemory.write(NiteTimeScreenIntensityEEPROMMemoryLocation, nightTimeScreenBrightness);  // First byte is the Night Time Brightness.

                                /// Remove all button objects before returning.
                                removeSetScreenPreferencesObjects();
                                return true;
                            }
                        else
                            {
                                #if defined(DEBUG_SUB_SET_SCREEN_PREFERENCES)
                                    Serial.print(F(" --- SetScreenPreferences function function. The numeric keypad function produced an ERROR!\n"));
                                    Serial.println(numberEnteredFromKeypad, 3);
                                    Serial.println(F(""));
                                #endif
                            
                                /// Remove all button objects before returning.
                                removeSetScreenPreferencesObjects();
                                return false;
                            }
                    }       
            }
        else
            {
                #if defined(DEBUG_SUB_SET_SCREEN_PREFERENCES)
                    Serial.println(F(" --- SetScreenPreferences function function. Waited 8 seconds and found no touch.\n"));
                #endif
            
                tft.fillScreen(BLACK);  // Clear the tft screen.

                /// Remove all button objects before returning.
                removeSetScreenPreferencesObjects();
                return false;
            }

        /// Remove all button objects before returning.
        removeSetScreenPreferencesObjects();
        return false;
    }


/*******************************************************************************************************************
 *                   This function Destroys all Objects created by the Set Time Zpnes.
 * 
 * Needs:
 *   Nothing
 * Returns:
 *   Nothing
 *******************************************************************************************************************/
void removeSetTimeZoneObjects(void)
    {
        /// Remove all button objects before returning.

        #if defined(DEBUG_SUB_REMOVE_SET_TIME_ZONE_OBJECTS)
            Serial.println(F("\n --- This is the remove Set Time Zone Objects Sub. It removes the objects created in the set preferences sub..."));
        #endif

        HawaiiTimeZone.~SelectableShapeButton();
        PacificTimeZone.~SelectableShapeButton();
        MountainTimeZone.~SelectableShapeButton();
        CentralTimeZone.~SelectableShapeButton();
        EasternTimeZone.~SelectableShapeButton();
        PuertoRicoUSVirginIslandsTimeZone.~SelectableShapeButton();
        ArgentinaTimeZone.~SelectableShapeButton();
        LondonTimeZone.~SelectableShapeButton();
        CentralEuTimeZone.~SelectableShapeButton();
        EasternEuTimeZone.~SelectableShapeButton();
        IndiaTimeZone.~SelectableShapeButton();
        AustraliaEasternTimeZone.~SelectableShapeButton();  // +10 Hours

        #if defined(DEBUG_SUB_REMOVE_SET_TIME_ZONE_OBJECTS)
            Serial.println(F(" --- Finished removing the Button Box objects..."));
        #endif
    }


/*******************************************************************************************************************
*  This funtion gives lets you choose your time zone from several choices.
*
* Needs:
*   Nothing.
*
* Returns:
*   boolean:
*       pass(true).
*       fail(false).
*******************************************************************************************************************/
bool setTimeZone(void)
    {
        TouchScreenPoints_t postionsJustTouched;
        postionsJustTouched.xPosition = 0;
        postionsJustTouched.yPosition = 0;
        
        #if defined(DEBUG_SUB_SET_TIME_ZONE)
            Serial.println(F("\n --- This is the setTimeZone Sub. It draws 12 Button boxes on the screen with text in them..."));
            Serial.println(F(" --- Now clearing the TFT Screen..."));
        #endif
        
        tft.fillScreen(BLACK);  // Clear the tft screen.
        
        HawaiiTimeZone.draw();
        PacificTimeZone.draw();
        MountainTimeZone.draw();
        CentralTimeZone.draw();
        EasternTimeZone.draw();
        PuertoRicoUSVirginIslandsTimeZone.draw();
        ArgentinaTimeZone.draw();
        LondonTimeZone.draw();
        CentralEuTimeZone.draw();
        EasternEuTimeZone.draw();
        IndiaTimeZone.draw();
        AustraliaEasternTimeZone.draw();  // +10 Hours
        
        #if defined(DEBUG_SUB_SET_TIME_ZONE)
            Serial.println(F(" --- This is the setTimeZone Sub. Their should be 12 boxes on the screen with the 12 Time zones in them."));
        #endif
        
        if (waitForAnotherTouch() == true)  //  Wait for Another touch returns true if touch was found otherwise false.
            {
                // Get the x and y  position of the touch.
                postionsJustTouched.xPosition = (1023 - touchData.t1x);  // Transposing x and y because the TFT is in Landscape mode.
                postionsJustTouched.yPosition = (599 - touchData.t1y);  // Transposing x and y because the TFT is in Landscape mode.

                // This is the first box from the left on top row.
                if ( HawaiiTimeZone.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_TIME_ZONE)
                            Serial.println(F(" --- This is the setTimeZone Sub. - We have a hit inside the Hawaii Time Zone box, Setting the Time Zone to Hawaii Time!"));
                        #endif
                                    
                        // Tell GPS to get data from satellites with the time it in.
                        #if defined(USINGGPS)
                            updateGPSFlag = true;
                        #endif

                        tzIndex = 28;  // Indexes the timezones[] array, 11 is HST.
                        tz = timezones[tzIndex];  // This variable is used to determine which time zone we are using.
                        eepromMemory.write(TimeZoneSettingLocation, tzIndex);

                        /// Remove all button objects before returning.
                        removeSetTimeZoneObjects();
                        return true;

                    }
            
                // This is the second box from the left on top row.
                else if ( PacificTimeZone.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_TIME_ZONE)
                            Serial.println(F(" --- This is the setTimeZone Sub. We have a hit inside the Pacifix Time Zone box, Setting the Time zone to Pacific Time."));
                        #endif
                                                        
                        // Tell GPS to get data from satellites with the time it in.
                        #if defined(USINGGPS)
                            updateGPSFlag = true;
                        #endif

                        tzIndex = 26;  // Indexes the timezones[] array, 10 is PST.
                        tz = timezones[tzIndex];
                        eepromMemory.write(TimeZoneSettingLocation, tzIndex);
                        
                        /// Remove all button objects before returning.
                        removeSetTimeZoneObjects();
                        return true;
                    }
            
                // This is the third box from the left on top row.
                else if ( MountainTimeZone.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_TIME_ZONE)
                            Serial.println(F(" --- This is the setTimeZone Sub. We have a hit inside the Mountain Time Zone box, Setting the Time zone to Mountain Time."));
                        #endif
                                                        
                        // Tell GPS to get data from satellites with the time it in.
                        #if defined(USINGGPS)
                            updateGPSFlag = true;
                        #endif

                        tzIndex = 24;  // Indexes the timezones[] array, 8 is MST.
                        tz = timezones[tzIndex];
                        eepromMemory.write(TimeZoneSettingLocation, tzIndex);

                        /// Remove all button objects before returning.
                        removeSetTimeZoneObjects();
                        return true;
                    }
            
                // This is the fourth box from the left on top row.
                else if ( CentralTimeZone.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_TIME_ZONE)
                            Serial.println(F(" --- This is the setTimeZone Sub. We have a hit inside the Central time Zone box, Setting the Time Zone to Central Time."));
                        #endif
                                                        
                        // Tell GPS to get data from satellites with the time it in.
                        #if defined(USINGGPS)
                            updateGPSFlag = true;
                        #endif

                        tzIndex = 23;  // Indexes the timezones[] array, 7 is CST.
                        tz = timezones[tzIndex];
                        eepromMemory.write(TimeZoneSettingLocation, tzIndex);

                        /// Remove all button objects before returning.
                        removeSetTimeZoneObjects();
                        return true;
                    }
                
                // This is the first box from the left on second row.
                else if ( EasternTimeZone.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_TIME_ZONE)
                            Serial.println(F(" --- This is the setTimeZone Sub. We have a hit inside the Eastern time Zone box, Setting the Time Zone to Eastern Time."));
                        #endif
                                                        
                        #if defined(USINGGPS)
                            updateGPSFlag = true;
                        #endif

                        tzIndex = 22;  // Indexes the timezones[] array, 22 is EST.

                        #if defined(DEBUG_SUB_SET_TIME_ZONE)
                            Serial.println(F(" --- This is the setTimeZone Sub. Set the txIndes to 22 for Eastern Time."));
                        #endif

                        tz = timezones[tzIndex];

                        #if defined(DEBUG_SUB_SET_TIME_ZONE)
                            Serial.println(F(" --- This is the setTimeZone Sub. Writing the new Time Zone to EEPROM."));
                        #endif

                        eepromMemory.write(TimeZoneSettingLocation, tzIndex);
                        
                        /// Remove all button objects before returning.
                        removeSetTimeZoneObjects();
                        return true;
                    }
                
                // This is the second box from the left on second row.
                else if ( PuertoRicoUSVirginIslandsTimeZone.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_TIME_ZONE)
                            Serial.println(F(" --- This is the setTimeZone Sub. We have a hit inside the Puerto Rico time Zone box, Setting the Time Zone to Puerto Rico Time."));
                        #endif
                                                        
                        // Tell GPS to get data from satellites with the time it in.
                        #if defined(USINGGPS)
                            updateGPSFlag = true;
                        #endif

                        tzIndex = 21;  // Indexes the timezones[] array, 6 is Puerto Rico time.
                        tz = timezones[tzIndex];
                        eepromMemory.write(TimeZoneSettingLocation, tzIndex);

                        /// Remove all button objects before returning.
                        removeSetTimeZoneObjects();
                        return true;
                    }
                
                // This is the third box from the left on second row.
                else if ( ArgentinaTimeZone.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_TIME_ZONE)
                            Serial.println(F(" --- This is the setTimeZone Sub. We have a hit inside the Argentina time Zone box, Setting the Time Zone to Argentina Time."));
                            Serial.println(F(" --- This is the setTimeZone Sub. Setting the updateGPSFlag."));
                        #endif
                                                        
                        // Tell GPS to get data from satellites with the time it in.
                        #if defined(USINGGPS)
                            updateGPSFlag = true;
                        #endif

                        tzIndex = 20;  // Indexes the timezones[] array, 8 is Argentina time.

                        #if defined(DEBUG_SUB_SET_TIME_ZONE)
                            Serial.println(F(" --- This is the setTimeZone Sub. Set the txIndez to 20 for Argentina Time."));
                        #endif

                        tz = timezones[tzIndex];

                        #if defined(DEBUG_SUB_SET_TIME_ZONE)
                            Serial.println(F(" --- This is the setTimeZone Sub. Writing the new Time Zone to EEPROM."));
                        #endif
                        eepromMemory.write(TimeZoneSettingLocation, tzIndex);
    
                        /// Remove all button objects before returning.
                        removeSetTimeZoneObjects();
                        return true;
                    }
                                    
                // This is the forth box from the left on second row.
                else if ( LondonTimeZone.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_TIME_ZONE)
                            Serial.println(F(" --- This is the setTimeZone Sub. We have a hit inside the London time Zone box, Setting the Time Zone to London Time."));
                        #endif
                                                        
                        // Tell GPS to get data from satellites with the time it in.
                        #if defined(USINGGPS)
                            updateGPSFlag = true;
                        #endif

                        tzIndex = 16;  // Indexes the timezones[] array, 16 is London ST.
                        tz = timezones[tzIndex];
                        eepromMemory.write(TimeZoneSettingLocation, tzIndex);

                        /// Remove all button objects before returning.
                        removeSetTimeZoneObjects();
                        return true;
                    }
                
                // This is the first box from the left on bottom row.
                else if ( CentralEuTimeZone.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_TIME_ZONE)
                            Serial.println(F(" --- This is the setTimeZone Sub. We have a hit inside the Central Eu Time Zone box, Setting the Time Zone to Central Eu Time Zone."));
                        #endif
                                                        
                        // Tell GPS to get data from satellites with the time it in.
                        #if defined(USINGGPS)
                            updateGPSFlag = true;
                        #endif

                        tzIndex = 15;  // Indexes the timezones[] array, 15 is Central EU time.
                        tz = timezones[tzIndex];
                        eepromMemory.write(TimeZoneSettingLocation, tzIndex);

                        /// Remove all button objects before returning.
                        removeSetTimeZoneObjects();
                        return true;
                    }
                
                // This is the second box from the left on bottom row.
                else if ( EasternEuTimeZone.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_TIME_ZONE)
                            Serial.println(F(" --- This is the setTimeZone Sub. We have a hit inside the Eastern Eu Time Zone box, Setting the Time Zone to Eastern Eu Time Zone."));
                        #endif
                                                        
                        // Tell GPS to get data from satellites with the time it in.
                        #if defined(USINGGPS)
                            updateGPSFlag = true;
                        #endif

                        tzIndex = 14;  // Indexes the timezones[] array, 14 is Eastern EU time.
                        tz = timezones[tzIndex];
                        eepromMemory.write(TimeZoneSettingLocation, tzIndex);

                        /// Remove all button objects before returning.
                        removeSetTimeZoneObjects();
                        return true;
                    }
                
                // This is the third box from the left on bottom row.
                else if ( IndiaTimeZone.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_TIME_ZONE)
                            Serial.println(F(" --- This is the setTimeZone Sub. We have a hit inside the India Time Zone box, Setting the Time Zone to IndiaTime Zone."));
                        #endif
                                                        
                        // Tell GPS to get data from satellites with the time it in.
                        #if defined(USINGGPS)
                            updateGPSFlag = true;
                        #endif

                        tzIndex = 8;  // Indexes the timezones[] array, 8 is India time.
                        tz = timezones[tzIndex];
                        eepromMemory.write(TimeZoneSettingLocation, tzIndex);

                        /// Remove all button objects before returning.
                        removeSetTimeZoneObjects();
                        return true;
                    }
                
                // This is the forth box from the left on bottom row.
                else if ( AustraliaEasternTimeZone.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_TIME_ZONE)
                            Serial.println(F(" --- This is the setTimeZone Sub. We have a hit inside the Eastern Australia Time Zone box, Setting the Time Zone to Eastern Australia Time Zone."));
                        #endif
                                                        
                        // Tell GPS to get data from satellites with the time it in.
                        #if defined(USINGGPS)
                            updateGPSFlag = true;
                        #endif

                        tzIndex = 14;  // Indexes the timezones[] array, 14 is Eastern Australia time.
                        tz = timezones[tzIndex];
                        eepromMemory.write(TimeZoneSettingLocation, tzIndex);

                        /// Remove all button objects before returning.
                        removeSetTimeZoneObjects();
                        return true;
                    }
            }
        
        else
            {
                #if defined(DEBUG_SUB_SET_TIME_ZONE)
                    Serial.println(F(" --- This is the setTimeZone Sub: Waited 8 seconds and found no touch."));
                #endif
            
                tft.fillScreen(BLACK);  // Clear the tft screen.
            
                /// Remove all button objects before returning.
                        removeSetTimeZoneObjects();
                return false;
            }

        /// Remove all button objects before returning.
                        removeSetTimeZoneObjects();
        return false;
        
    }


/*******************************************************************************************************************
*  This funtion sets the day of the week in the RTC (DS3231).
*
* Needs:
*   dayOfWeek:
*       uint_8t number from 1 to 7 for the days of the week starting with Sunday as day 1.
*
* Returns:
*   boolean:
*       pass(true).
*       fail(false).
*******************************************************************************************************************/
bool setRTCDayOfWeek(uint8_t dayOfWeek)
{
    tmElements_t tmElementsStruct;
    
    if (!RTC.read(tmElementsStruct))  // Read the DS1307 RTC to get the Day of the Week
        {
            if (RTC.chipPresent())
                {
                    #if defined(DEBUG44)
                        Serial.println(F("The DS3231 is stopped.  Please run the SetTime"));
                        Serial.println(F("example to initialize the time and begin running."));
                        Serial.println();
                    #endif
                    return false;
                }
            else
                {
                    #if defined(DEBUG44)
                        Serial.println(F("DS3231 read error!  Please check the circuitry."));
                        Serial.println();
                    #endif
                    return false;
                }
        }
    // Check to see if the day of the week passed in is within range.
    if (dayOfWeek < 1 || dayOfWeek > 7)
        {
            return false;
        }
    
    tmElementsStruct.Wday = dayOfWeek;  // Set the Day of the Week.
    
    #if defined(DEBUG44)
        Serial.print(F("This is the Day of the Week: "));
        Serial.println(tmElementsStruct.Wday, DEC);
    #endif
    
    // and configure the DS1307 RTC with this info
    if (!RTC.write(tmElementsStruct))
        {
            if (RTC.chipPresent())
                {
                    #if defined(DEBUG44)
                        Serial.println(F("The DS3231 is stopped.  Please run the SetTime"));
                        Serial.println(F("example to initialize the time and begin running."));
                        Serial.println();
                    #endif
                    return false;
                }
            else
                {
                    #if defined(DEBUG44)
                        Serial.println(F("DS3231 read error!  Please check the circuitry."));
                        Serial.println();
                    #endif
                    return false;
                }
        }
    else
        {
            currentDayOfWeek = (tmElementsStruct.Wday);
            return true;  // Passed tests day of week is set!
        }
}


/*******************************************************************************************************************
 *                   This function Destroys all Objects created by the Set Day Of The Week.
 * 
 * Needs:
 *   Nothing
 * Returns:
 *   Nothing
 *******************************************************************************************************************/
void removeSetDayOfTheWeekObjects(void)
    {
        /// Remove all button objects before returning.

        #if defined(DEBUG_SUB_REMOVE_SET_DAY_OF_THE_WEEK_OBJECTS)
            Serial.println(F("\n --- This is the remove Set Day of the Week Objects Sub. It removes the objects created in the set preferences sub..."));
        #endif

        Sunday.~SelectableShapeButton();
        Monday.~SelectableShapeButton();
        Tuesday.~SelectableShapeButton();
        Wednesday.~SelectableShapeButton();
        Thursday.~SelectableShapeButton();
        Friday.~SelectableShapeButton();
        Saturday.~SelectableShapeButton();

        #if defined(DEBUG_SUB_REMOVE_SET_DAY_OF_THE_WEEK_OBJECTS)
            Serial.println(F(" --- Finished removing the Button Box objects..."));
        #endif
    }


/*******************************************************************************************************************
*  This funtion lets you choose which day of the week today is.
*
* Needs:
*   Nothing.
*
* Returns:
*   pass(true).
*   fail(false).
*******************************************************************************************************************/
bool setDayOfWeek(void)
    {
        TouchScreenPoints_t postionsJustTouched;
        postionsJustTouched.xPosition = 0;
        postionsJustTouched.yPosition = 0;

        
        xPositionOfTouchedSpot = 0;
        yPositionOfTouchedSpot = 0;
        
        #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
            Serial.println(F("\n --- This is the setDayOfWeek Sub. It draws 7 Button boxes on the screen with text in them..."));
            Serial.println(F(" --- Now clearing the TFT Screen..."));
        #endif
        
        tft.fillScreen(BLACK);  // Clear the tft screen.
        
        #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
            Serial.println(F(" --- Now Placing the 7 Button Boxes on the TFT Screen..."));
        #endif
        Sunday.draw();
        Monday.draw();
        Tuesday.draw();
        Wednesday.draw();
        Thursday.draw();
        Friday.draw();
        Saturday.draw();

        #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
            Serial.println(F(" --- This is the setDayOfWeek Sub. Their should be 7 boxes on the screen with the days of the week in them."));
        #endif
        
        if (waitForAnotherTouch() == true)  //  Wait for Another touch returns true if touch was found otherwise false.
            {
                // Get the x and y  position of the touch.
                postionsJustTouched.xPosition = (1023 - touchData.t1x);  // Transposing x and y because the TFT is in Landscape mode.
                postionsJustTouched.yPosition = (599 - touchData.t1y);  // Transposing x and y because the TFT is in Landscape mode.

                // This is the first box on top from the left.
                if ( Sunday.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
                            Serial.println(F(" --- This is the setDayOfWeek Sub. setDayOfWeek Section - We have a hit inside the Sunday box, Setting the day of the week to Sunday!"));
                        #endif
                
                        if( !setRTCDayOfWeek((uint8_t) 1) )
                            {
                                #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
                                    Serial.println(F(" --- Setting the DS1307 day of the week to Sunday was Unsuccessful!"));
                                #endif

                                
                                /// Remove all button objects before returning.
                                removeSetDayOfTheWeekObjects();
                                return false;  // Setting day of week failed.
                            }
                        else
                            {
                                #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
                                    Serial.println(F(" --- Setting the DS1307 day of the week to Sunday was Successful!"));
                                #endif

                                /// Remove all button objects before returning.
                                removeSetDayOfTheWeekObjects();
                                return true;  // We are done setting the Day of the Week
                            }
                    }
            
                // This is the second box on the top from the left.
                else if ( Monday.OnTouch(postionsJustTouched) == ON_RNDRECT )
                        {
                            #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
                                Serial.println(F(" --- This is the setDayOfWeek Sub. We have a hit inside the set Monday box, Setting the Day of the Week to Monday."));
                            #endif
                            if( !setRTCDayOfWeek((uint8_t) 2) )
                                {
                                    #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
                                        Serial.println(F(" --- Setting the DS1307 day of the week to Monday was Unsuccessful!"));
                                    #endif

                                    /// Remove all button objects before returning.
                                    removeSetDayOfTheWeekObjects();
                                    return false;  // Setting day of week failed.
                                }
                            else
                                {
                                    #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
                                        Serial.println(F(" --- Setting the DS1307 day of the week to Monday was Successful!"));
                                    #endif

                                    /// Remove all button objects before returning.
                                    removeSetDayOfTheWeekObjects();
                                    return true;  // We are done setting the Day of the Week
                                }
                        }
            
                // This is the third box on the top from the left.
                else if ( Tuesday.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
                            Serial.println(F(" --- This is the setDayOfWeek Sub. We have a hit inside the set Tuesday box, Setting the Day of the Week to Tuesday."));
                        #endif
                        if( !setRTCDayOfWeek((uint8_t) 3) )
                            {
                                #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
                                    Serial.println(F(" --- Setting the DS1307 day of the week to Monday was Unsuccessful!"));
                                #endif

                                /// Remove all button objects before returning.
                                removeSetDayOfTheWeekObjects();
                                return false;  // Setting day of week failed.
                            }
                        else
                            {
                                #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
                                    Serial.println(F(" --- Setting the DS1307 day of the week to Monday was Successful!"));
                                #endif

                                /// Remove all button objects before returning.
                                removeSetDayOfTheWeekObjects();
                                return true;  // We are done setting the Day of the Week
                            }
                    }

                // This is the forth box on the top from the left.
                else if ( Wednesday.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
                            Serial.println(F(" --- This is the setDayOfWeek Sub. We have a hit inside the set Tuesday box, Setting the Day of the Week to Tuesday."));
                        #endif
                        if( !setRTCDayOfWeek((uint8_t) 4) )
                            {
                                #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
                                    Serial.println(F(" --- Setting the DS1307 day of the week to Monday was Unsuccessful!"));
                                #endif

                                /// Remove all button objects before returning.
                                removeSetDayOfTheWeekObjects();
                                return false;  // Setting day of week failed.
                            }
                        else
                            {
                                #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
                                    Serial.println(F(" --- Setting the DS1307 day of the week to Monday was Successful!"));
                                #endif

                                /// Remove all button objects before returning.
                                removeSetDayOfTheWeekObjects();
                                return true;  // We are done setting the Day of the Week
                            }
                    }

            
                // This is the first box on bottom from the left.
                else if ( Thursday.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
                            Serial.println(F("\n This is the setDayOfWeek Sub. We have a hit inside the set Thursday box, Setting the Day of the Week to Thursday."));
                        #endif
                        if( !setRTCDayOfWeek((uint8_t) 5) )
                            {
                                #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
                                    Serial.println(F(" --- Setting the DS1307 day of the week to Monday was Unsuccessful!"));
                                #endif

                                /// Remove all button objects before returning.
                                removeSetDayOfTheWeekObjects();
                                return false;  // Setting day of week failed.
                            }
                        else
                            {
                                #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
                                    Serial.println(F(" --- Setting the DS1307 day of the week to Monday was Successful!"));
                                #endif

                                /// Remove all button objects before returning.
                                removeSetDayOfTheWeekObjects();
                                return true;  // We are done setting the Day of the Week
                            }
                    }
            
                // This is the second box on the bottom from the left.
                else if ( Friday.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
                            Serial.println(F(" --- This is the setDayOfWeek Sub. We have a hit inside the set Friday box, Setting the Day of the Week to Friday."));
                        #endif
                        if( !setRTCDayOfWeek((uint8_t) 6) )
                            {
                                #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
                                    Serial.println(F(" --- Setting the DS1307 day of the week to Monday was Unsuccessful!"));
                                #endif

                                /// Remove all button objects before returning.
                                removeSetDayOfTheWeekObjects();
                                return false;  // Setting day of week failed.
                            }
                        else
                            {
                                #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
                                    Serial.println(F(" --- Setting the DS1307 day of the week to Monday was Successful!"));
                                #endif

                                /// Remove all button objects before returning.
                                removeSetDayOfTheWeekObjects();
                                return true;  // We are done setting the Day of the Week
                            }
                    }
            
                // This is the third box on the bottom from the left.
                else if ( Saturday.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
                            Serial.println(F(" --- his is the setDayOfWeek Sub. We have a hit inside the set Saturday box, Setting the Day of the Week to Saturday."));
                        #endif
                        if( !setRTCDayOfWeek((uint8_t) 7) )
                            {
                                #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
                                    Serial.println(F(" --- Setting the DS1307 day of the week to Monday was Unsuccessful!"));
                                #endif

                                /// Remove all button objects before returning.
                                removeSetDayOfTheWeekObjects();
                                return false;  // Setting day of week failed.
                            }
                        else
                            {
                                #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
                                    Serial.println(F(" --- Setting the DS1307 day of the week to Monday was Successful!"));
                                #endif

                                /// Remove all button objects before returning.
                                removeSetDayOfTheWeekObjects();
                                return true;  // We are done setting the Day of the Week
                            }
                    }
            }
        else
            {
                #if defined(DEBUG_SUB_SET_DAY_OF_WEEK)
                    Serial.println(F(" --- This is the setDayOfWeek Sub: Waited 8 seconds and found no touch."));
                #endif
            
                tft.fillScreen(BLACK);  // Clear the tft screen.
            
                /// Remove all button objects before returning.
                removeSetDayOfTheWeekObjects();
                return false;
            }

        /// Remove all button objects before returning.
        removeSetDayOfTheWeekObjects();
        return false;
        
    }


/*******************************************************************************************************************
 *                   This function Destroys all Objects created by the Set Time Preferences.
 * 
 * Needs:
 *   Nothing
 * Returns:
 *   Nothing
 *******************************************************************************************************************/
void removeSetTimePreferencesObjects(void)
    {
        #if defined(DEBUG_SUB_REMOVE_SET_TIME_PREFERENCES_OBJECTS)
            Serial.println(F("\n --- This is the remove Set Preferences Objects Sub. It removes the objects created in the set preferences sub..."));
        #endif
        /// Remove all button objects before returning.
        SetTimeZone.~SelectableShapeButton();
        SetWeekday.~SelectableShapeButton();
        SetTimeFromGPS.~SelectableShapeButton();
        SetDayliteSavings.~SelectableShapeButton();
        #if defined(DEBUG_SUB_REMOVE_SET_TIME_PREFERENCES_OBJECTS)
            Serial.println(F(" --- Finished removing the Button Box objects..."));
        #endif
    }


/*******************************************************************************************************************
*                        This preference panel Sets Various Time Preferences to your liking.
*   It puts up 10 button boxes on the screen with the following titles:
*       Set Your Time zone:        Set the Time Zone for where you live (ET, CT, MT, PT).
*       Set The Day of the Week:   Set the current day of the week (Sun, Mon, Tues, Wed, Thurs, Fri, Sat).
*       Set Time from GPS:         Sets the DS3231 Real Time Clock to the Time from the GPS Module (GMT).
*       Identify Tmps Devs:        Identify's the DS18B20 Temp devices on the 1 Wire Bus.
*       Plot Temp Data on TFT:     This puts up the DS18B20 Temp Data on the TFT in Horizontal charts.
*       Not Used:                  TBD
*       Not Used:                  TBD
*       Not Used:                  TBD
* ------------------------------------- Set Time Preferences -----------------------------------------
*
* Needs:
*   Nothing
* Returns:
*   pass(true).
*   fail(false).
*******************************************************************************************************************/
bool setTimePreferences(void)
    {
        TouchScreenPoints_t postionsJustTouched;
        postionsJustTouched.xPosition = 0;
        postionsJustTouched.yPosition = 0;

        
        xPositionOfTouchedSpot = 0;
        yPositionOfTouchedSpot = 0;
        
        #if defined(DEBUG_SUB_SET_TIME_PREFERENCES)
            Serial.println(F("\n --- This is the setTimePreferences Sub. It draws 3 Button boxes on the screen with text in them..."));
            Serial.println(F(" --- Now clearing the TFT Screen..."));
        #endif
        
        tft.fillScreen(BLACK);  // Clear the tft screen.
        
        #if defined(DEBUG_SUB_SET_TIME_PREFERENCES)
            Serial.println(F(" --- Now Placing the 3 Button Boxes on the TFT Screen..."));
        #endif
        SetTimeZone.draw();
        SetWeekday.draw();
        SetTimeFromGPS.draw();
        //SetDayliteSavings.draw();
        
        #if defined(DEBUG_SUB_SET_TIME_PREFERENCES)
            Serial.println(F("This is the setTimePreferences Sub. Their should be 3 boxes on the screen with text in them."));
        #endif
        
        if (waitForAnotherTouch() == true)  //  Wait for Another touch returns true if touch was found otherwise false.
            {
                // Get the x and y  position of the touch.
                postionsJustTouched.xPosition = (1023 - touchData.t1x);  // Transposing x and y because the TFT is in Landscape mode.
                postionsJustTouched.yPosition = (599 - touchData.t1y);  // Transposing x and y because the TFT is in Landscape mode.

                // This is the first box on top from the left.
                if ( SetTimeZone.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_TIME_PREFERENCES)
                            Serial.println(F("\nThis is the setTimePreferences Sub.  - We have a hit inside the set Time Zone box, Setting the timezone to your choice!"));
                        #endif
                        
                        setTimeZone();  // This function sets the local time zone according to your choice.
                
                        /// Remove all button objects before returning.
                        removeSetTimePreferencesObjects();
                        return true;
                    }
            
                // This is the second box on the top from the left.
                else if ( SetWeekday.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_TIME_PREFERENCES)
                            Serial.println(F("\nThis is the setTimePreferences Sub. We have a hit inside the set setDayOfWeek box, Setting the Day of the Week."));
                        #endif
                        
                        setDayOfWeek();  // Set today's day of the week (Sun -> Sat).
                
                        /// Remove all button objects before returning.
                        removeSetTimePreferencesObjects();
                        return true;
                    }
            
                // This is the first box on the bottom from the left.
                else if ( SetTimeFromGPS.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_TIME_PREFERENCES)
                            Serial.println(F("\nThis is the setTimePreferences Sub. We have a hit inside the set setTimeFromGPS box,  Setting the RTC from the GPS Module."));
                        #endif

                        #if defined(USINGGPS)
                            if (updateTimeFromGPS())  // This gets the GMT Time from the GPS attached to Serial port 1, returns false if good or true if bad.
                                {
                                    #if defined(DEBUG30)
                                        Serial.println(F("Error: Did not update DS3231 Clock with GPS time!"));
                                        Serial.print(F("statusDotColor is: "));
                                        Serial.println(statusDotColor);
                                        Serial.print(F("UTCTimeCorrected flag: "));
                                        Serial.println(UTCTimeCorrected);
                                    #endif
                                }
                        #endif
                
                        /// Remove all button objects before returning.
                        removeSetTimePreferencesObjects();
                        return true;
                    }

            }
        else
            {
                #if defined(DEBUG_SUB_SET_TIME_PREFERENCES)
                    Serial.println(F("This is the setTimePreferences Sub: Waited 8 seconds and found no touch."));
                #endif
            
                tft.fillScreen(BLACK);  // Clear the tft screen.

                /// Remove all button objects before returning.
                removeSetTimePreferencesObjects();
                return false;
            }

        /// Remove all button objects before returning.
        removeSetTimePreferencesObjects();
        return false;
    }


/*******************************************************************************************************************
 *                   This function Destroys all Objects created by the Set Preferences.
 * 
 * Needs:
 *   Nothing
 * Returns:
 *   Nothing
 *******************************************************************************************************************/
void removeSetPreferencesObjects(void)
    {
        #if defined(DEBUG_SUB_REMOVE_SET_PREFERENCES_OBJECTS)
            Serial.println(F("\n --- This is the remove Set Preferences Objects Sub. It removes the objects created in the set preferences sub..."));
        #endif
        /// Remove all button objects before returning.

        #if defined(DEBUG_SUB_REMOVE_SET_PREFERENCES_OBJECTS)
            Serial.println(F(" --- Removing SetTimePreferences Button..."));
        #endif
        SetTimePreferences.~SelectableShapeButton();

        #if defined(DEBUG_SUB_REMOVE_SET_PREFERENCES_OBJECTS)
            Serial.println(F(" --- Removing SetRainPreferences Button..."));
        #endif
        SetRainPreferences.~SelectableShapeButton();

        #if defined(DEBUG_SUB_REMOVE_SET_PREFERENCES_OBJECTS)
            Serial.println(F(" --- Removing SetTempSensorsPreferences Button..."));
        #endif
        SetTempSensorsPreferences.~SelectableShapeButton();

        #if defined(DEBUG_SUB_REMOVE_SET_PREFERENCES_OBJECTS)
            Serial.println(F(" --- Removing TFTSettings Button..."));
        #endif
        TFTSettings.~SelectableShapeButton();

        #if defined(DEBUG_SUB_REMOVE_SET_PREFERENCES_OBJECTS)
            Serial.println(F(" --- Removing ResetMaster Button..."));
        #endif
        ResetMaster.~SelectableShapeButton();

        #if defined(DEBUG_SUB_REMOVE_SET_PREFERENCES_OBJECTS)
            Serial.println(F(" --- Removing ResetSlave Button..."));
        #endif
        ResetSlave.~SelectableShapeButton();

        #if defined(DEBUG_SUB_REMOVE_SET_PREFERENCES_OBJECTS)
            Serial.println(F(" --- Finished removing the Button Box objects...\n"));
        #endif
    }


/*******************************************************************************************************************
*                               This function adjusts the preferences to your liking.
*   It puts up 6 button boxes on the screen with the following titles:
*   It puts up 6 button boxes on the screen with the following titles:
*       SetTimePreferences:         Set Time Preferences.
*       SetRainPreferences:         Set Rain Preferences.
*       SetTempSensorsPreferences:  Set Temp Sensors Preferences.
*       SetCoolerPreferences:       Set Cooler Preferences.
*       Not Used:                   TBD
*       Not Used:                   TBD
* ------------------------------------------ SET PREFERENCES-------------------------------------------------------
* Needs:
*   Nothing
* Returns:
*   pass(true).
*   fail(false).
*******************************************************************************************************************/
bool setPreferences(void)
    {
        TPtouched = false;  // Reset the TPtouched flag.

        TouchScreenPoints_t postionsJustTouched;
        postionsJustTouched.xPosition = 0;
        postionsJustTouched.yPosition = 0;

        
        xPositionOfTouchedSpot = 0;
        yPositionOfTouchedSpot = 0;
        
        #if defined(DEBUG_SUB_SET_PREFERENCES)
            Serial.println(F("\n -- This is the setPreferences Sub. It draws 6 boxes on the screen with text in them..."));
            Serial.println(F(" -- Now clearing the TFT Screen..."));
        #endif
        
        tft.fillScreen(BLACK);  // Clear the tft screen.

        /// Put the touch buttons on the tft screen.
        #if defined(DEBUG_SUB_SET_PREFERENCES)
            Serial.println(F("\n --- Now Drawing the SetTimePreferences Button Box on the TFT Screen..."));
        #endif
        SetTimePreferences.draw();

        #if defined(DEBUG_SUB_SET_PREFERENCES)
            Serial.println(F("\n --- Now Drawing the SetRainPreferences Button Box on the TFT Screen..."));
        #endif
        SetRainPreferences.draw();

        #if defined(DEBUG_SUB_SET_PREFERENCES)
            Serial.println(F("\n --- Now Drawing the SetTempSensorsPreferences Button Box on the TFT Screen..."));
        #endif
        SetTempSensorsPreferences.draw();

        #if defined(DEBUG_SUB_SET_PREFERENCES)
            Serial.println(F("\n --- Now Drawing the TFT Settings Button Box on the TFT Screen..."));
        #endif
        TFTSettings.draw();

        #if defined(DEBUG_SUB_SET_PREFERENCES)
            Serial.println(F("\n --- Now Drawing the Reset Master Button Box on the TFT Screen..."));
        #endif
        ResetMaster.draw();

        #if defined(DEBUG_SUB_SET_PREFERENCES)
            Serial.println(F("\n --- Now Drawing the ResetSlave Button Box on the TFT Screen..."));
        #endif
        ResetSlave.draw();

        #if defined(DEBUG_SUB_SET_PREFERENCES)
            Serial.println(F("\n --- This is the setPreferences Sub. Their should be 6 boxes on the screen with text in them."));
        #endif
        
        if (waitForAnotherTouch() == true)  //  Wait for Another touch returns true if touch was found otherwise false.
            {
                // Get the x and y  position of the touch.
                postionsJustTouched.xPosition = (1023 - touchData.t1x);  // Transposing x and y because the TFT is in Landscape mode.
                postionsJustTouched.yPosition = (599 - touchData.t1y);  // Transposing x and y because the TFT is in Landscape mode.

                // This is the first box on top from the left.
                if ( SetTimePreferences.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_PREFERENCES)
                            Serial.println(F("\n --- setPreferences Section - We have a hit inside the SetTimePreferences box, Setting Time Preferences!\n"));
                        #endif
                        
                        setTimePreferences();
                        
                        tft.fillScreen(BLACK);  // Clear the tft screen.
                        //  Need to kill the setPreferences boxes on the screen

                        /// Remove all button objects before returning.
                        removeSetPreferencesObjects();
                        return true;
                    }
            
                // This is the second box on the top from the left.
                else if ( SetRainPreferences.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_PREFERENCES)
                            Serial.println(F("\n --- setTemperatureCalibrationOffset Section - We have a hit inside the Set Rain Preferences box!"));
                        #endif

                        /// Remove all button objects before returning.
                        removeSetPreferencesObjects();
                        return true;
                    }
            
                // This is the third box on the top from the left.
                else if ( SetTempSensorsPreferences.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_PREFERENCES)
                            Serial.println(F("\n --- setTemperatureCalibrationOffset Section - We have a hit inside the Set Temp Sensors Preferences box!"));
                        #endif

                        /// Remove all button objects before returning.
                        removeSetPreferencesObjects();
                        return true;
                    }
            
                // This is the first box on the left in the second row.
                else if ( TFTSettings.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_PREFERENCES)
                            Serial.println(F("\n --- setPreferences Section - We have a hit inside the TFT Settings button!\n"));
                        #endif

                        setScreenPreferences();
                        
                        tft.fillScreen(BLACK);  // Clear the tft screen.

                        /// Remove all button objects before returning.
                        removeSetPreferencesObjects();
                        return true;
                    }
            
                // This is the second box on bottom from the left.
                else if ( ResetMaster.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_PREFERENCES)
                            Serial.println(F("\n --- setPreferences Section - We have a hit inside the Reset Master box!\n"));
                        #endif
                        CPU_RESTART;  // This will restart the CPU and start the whole program from the beginning.
                        
                        tft.fillScreen(BLACK);  // Clear the tft screen.

                        /// Remove all button objects before returning.
                        removeSetPreferencesObjects();
                        return true;
                    }
            
                // This is the third box on the bottom from the left.
                else if ( ResetSlave.OnTouch(postionsJustTouched) == ON_RNDRECT )
                    {
                        #if defined(DEBUG_SUB_SET_PREFERENCES)
                            Serial.println(F("\n --- setTemperatureCalibrationOffset Section - We have a hit inside the Reset Slave box!"));
                        #endif

                        /// Remove all button objects before returning.
                        removeSetPreferencesObjects();
                        return true;
                    }
            }
        else
            {
                #if defined(DEBUG_SUB_SET_PREFERENCES)
                    Serial.println(F("\n --- This is the setPreferences Sub. Waited 8 seconds and found no touch.\n"));
                #endif
            
                tft.fillScreen(BLACK);  // Clear the tft screen.
                
                /// Remove all button objects before returning.
                removeSetPreferencesObjects();
                return false;
            }

        /// Remove all button objects before returning.
        removeSetPreferencesObjects();
        return false;
    }



/***************************************************************************************************************
* This function draws the Major and Minor tick marks in the circle.
***************************************************************************************************************/
void roundGaugeTickMarks(uint16_t x, uint16_t y, uint16_t r, int from, int to, float dev, int degrees , uint16_t color)
{
    float dsec;
    int i;
    for (i = from; i <= to; i += degrees)
    {
        dsec = i * (PI / 180);
        tft.drawLine(
                     x + (cos(dsec) * (r / dev)) + 1,
                     y + (sin(dsec) * (r / dev)) + 1,
                     x + (cos(dsec) * r) + 1,
                     y + (sin(dsec) * r) + 1,
                     color);
    }
}


/***************************************************************************************************************
* This function draws the Clock Face, White circle on black backround with major and minor tick marks, and the
* 12, 3, 6, and 9 around the inside of the clock lines.
* Needs:
*       pos[]:  Position array (16 bit integer):
*                       // Now set up the clock face:
*                       clockPos[0] = (tft.width() / 2);  // Clock center position in x direction (pixels).
*                       clockPos[1] = tft.height() / 2;  // Clock center position in y direction (pixels).
*                       clockPos[2] = (tft.height() / 2) - 60;  // Clock radius in pixels (600 / 2 - 60 = 240 pixels).
*       from: (unsigned 16 bit integer),
*       to: (unsigned 16 bit integer),
*       Circle_color:  The color of the inside of the circle,
*       Major_color:  The Major tick marks color,
*       Minor_color:  The Minor tick marks color.
* Where:
*       X Position array has 3 numbers, starting x position, starting y position, and the radius of the circle.
*       from:  is the first tick mark in degrees from the top center (12 o'clock position).
*       to:  is the last tick mark in degrees from the top center (12 o'clock position).
* Returns:  Nothing
*
***************************************************************************************************************/
void drawGauge(int16_t pos[], uint16_t from, uint16_t to, uint16_t Circle_color , uint16_t Major_color , uint16_t Minor_color)
{
    tft.drawCircle(pos[0], pos[1], pos[2], Circle_color); //draw instrument container
    tft.drawCircle(pos[0], pos[1], pos[2] + 1, Circle_color); //draw instrument container
    roundGaugeTickMarks(pos[0], pos[1], pos[2], from, to, 1.2, 30, Major_color);  // Draw Major Ticks every 30 degrees.
    if (pos[2] > 15) roundGaugeTickMarks(pos[0], pos[1], pos[2], from + 6, to - 6, 1.1, 6, Minor_color); // Draw minor ticks every 6 degrees.
    
    /// @brief Print the 12, 9 ,3, 6 on the clock face. 
    tft.setCursor ((pos[0] - 10 ), (pos[1] - pos[2]) + 50 );  // Size is set for 16 x 32 pixels.
    tft.print(F("12"));
    tft.setCursor (((pos[0] - pos[2]) + 44 ), (pos[1] - 6));
    tft.print(F("9"));
    tft.setCursor (((pos[0] + pos[2]) - 52 ), (pos[1] - 6));
    tft.print(F("3"));
    tft.setCursor ((pos[0] - 4 ) , (pos[1] + pos[2]) - 58 );
    tft.print(F("6"));
}


/********************************************************************************************************************
* This function draws the clock hands where ever you specify.
* These definitions are for the Clock functions.
* Define array for Clockface:
* int16_t clockPos[3] = {0, 0, 50}; //x size, y size, r Radius
*
* Define array for Time in hours, minutes, and seconds.
* uint8_t currentTime[3] = {0, 0, 0}; //hh, mm, ss
* int currentDate[3] = {0, 0, 0}; // Day, Month, Year
* Define colors for background, face, hh hand, mm hand, and ss hand.
* const uint16_t clockColors[5] = {BLACK, BLACK, CYAN, tftBLUE, RED};
*
* Define array with positions for hour hand X, hour hand Y, minute hand X, minute hand Y, second hand X, second hand Y
* uint16_t oldPos[6] = {0, 0, 0, 0, 0, 0};
*
* Need variable for the current time.
* unsigned long targetTime = 0;
*
*********************************************************************************************************************/
void drawClockHands(int16_t pos[], uint8_t curTime[], const uint16_t colors[])
{
    
    uint8_t hlen = (pos[2] / 2 - pos[2] / 12);
    uint8_t mlen = pos[2] / 2 - pos[2] / 4;
    uint8_t slen = pos[2] / 2 - pos[2] / 4;
    float hx = cos(((curTime[0] * 30 + (curTime[1] * 6 + (curTime[2] * 6) * 0.01666667) * 0.0833333) - 90) * 0.0174532925);
    float hy = sin(((curTime[0] * 30 + (curTime[1] * 6 + (curTime[2] * 6) * 0.01666667) * 0.0833333) - 90) * 0.0174532925);
    float mx = cos(((curTime[1] * 6 + (curTime[2] * 6) * 0.01666667) - 90) * 0.0174532925);
    float my = sin(((curTime[1] * 6 + (curTime[2] * 6) * 0.01666667) - 90) * 0.0174532925);
    float sx = cos(((curTime[2] * 6) - 90) * 0.0174532925);
    float sy = sin(((curTime[2] * 6) - 90) * 0.0174532925);
    
    // Erase just old hand positions
    tft.drawLine(oldPos[0], oldPos[1], pos[0] + 1, pos[1] + 1, colors[1]);
    tft.drawLine(oldPos[2], oldPos[3], pos[0] + 1, pos[1] + 1, colors[1]);
    tft.drawLine(oldPos[4], oldPos[5], pos[0] + 1, pos[1] + 1, colors[1]);
    // Draw new hand positions
    tft.drawLine(hx * (pos[2] - hlen) + pos[0] + 1, hy * (pos[2] - hlen) + pos[1] + 1, pos[0] + 1, pos[1] + 1, colors[2]);
    tft.drawLine(mx * (pos[2] - mlen) + pos[0] + 1, my * (pos[2] - mlen) + pos[1] + 1, pos[0] + 1, pos[1] + 1, colors[3]);
    tft.drawLine(sx * (pos[2] - slen) + pos[0] + 1, sy * (pos[2] - slen) + pos[1] + 1, pos[0] + 1, pos[1] + 1, colors[4]);
    tft.fillCircle(pos[0] + 1, pos[1] + 1, 3, colors[4]);
    
    // Update old x&y coords
    oldPos[4] = sx * (pos[2] - slen) + pos[0] + 1;
    oldPos[5] = sy * (pos[2] - slen) + pos[1] + 1;
    oldPos[2] = mx * (pos[2] - mlen) + pos[0] + 1;
    oldPos[3] = my * (pos[2] - mlen) + pos[1] + 1;
    oldPos[0] = hx * (pos[2] - hlen) + pos[0] + 1;
    oldPos[1] = hy * (pos[2] - hlen) + pos[1] + 1;
}


/***************************************************************************************************************
*   This function puts the Day of the Week on the screen where ever you specify on the TFT.
*   Needs:
*       x:      X position of the place to start writing.
*       y:      Y position of the place to start writing.
*       day:    Day of the week.
*
*   Returns:
*       Nothing. 
***************************************************************************************************************/
void drawPrintDayOfWeekToTFT(uint16_t x, uint16_t y, uint8_t day)
    {
        // The backround color is black which blanks out the previous text.

        tft.setCursor( x - (Xsize * 2) , YLINE18);  // Step down to the bottom to clear the Day.
        tft.print(F("            "));  // Clear the line (12 spaces) from the previous day of the week.


        // Now lets print the day of the week (Sunday -> Saturday)
            switch (day)  // Day can be 1 -> 7 inclusive.
                {
                    case 0:  // This means the day of the week was not initialized.
                        tft.setCursor( x , YLINE18 );  // Step down to the bottom to print the Day.
                        tft.print(F("Bad Day"));  // Clear the line (9 spaces) first to remove the remnants from previous print.
                        break;
            
                    case 1:  // This is Sunday (6 Characters)
                        tft.setCursor( x + ( ( Xsize / 2 ) ) , YLINE18 );  // Step down to the bottom to print the Day.
                        tft.print(F("Sunday"));
                        break;
            
                    case 2:  // This is Monday (6 Characters)
                        tft.setCursor( x + ( ( Xsize / 2 ) ) , YLINE18 );
                        tft.print(F("Monday"));
                        break;
            
                    case 3:  // This is Tuesday (7 Characters)
                        tft.setCursor( (x + ( Xsize / 2 ) ) , YLINE18 );
                        tft.print(F("Tuesday"));
                        break;
            
                    case 4:  // This is Wednesday (9 Characters)
                        tft.setCursor( x - (Xsize +( Xsize / 2 ) ) , YLINE18 );
                        tft.print(F("Wednesday"));
                        break;
            
                    case 5:  // This is Thursday (8 Characters)
                        tft.setCursor( x - ( Xsize / 2 ) , YLINE18 );
                        tft.print(F("Thursday"));
                        break;
            
                    case 6:  // This is Friday (6 Characters)
                        tft.setCursor( x + ( ( Xsize / 2 ) ) , YLINE18 );
                        tft.print(F("Friday"));
                        break;
            
                    case 7:  // This is Saturday (8 Characters)
                        tft.setCursor( x - ( Xsize / 2 ) , YLINE18 );
                        tft.print(F("Saturday"));
                        break;
            
                    default:
                        tft.setCursor( x , YLINE18 );  // Step down to the bottom to print the Day.
                        tft.print(F("Bad Day"));  // Clear the line (9 spaces) first to remove the remnants from previous print.
                        break;
                }

        // Now lets return to the normal color text and backround (BLACK).
        if (nightTimeFlag == false)
            {
                tft.setTextColor( WHITE, BLACK);    
            }
        else
            {
                tft.setTextColor(RED, BLACK);
            }
    }


/***************************************************************************************************************
*   This function puts the time, date, and Day of the Week on the screen where ever you specify on the TFT.
*   We are not using 12 Hr time (Boolean am/pm is false), we are using military time.
*   This is position when called:
*       clockPos[0](Center of TFT Screen) - (fontXsize * 3)) , YLINE6, currentTime[0](Hour), currentTime[1](Minutes),
*       currentTime[2](Seconds), currentDayOfWeek, currentDate[0](Day), currentDate[1](Month), currentDate[2](Year), false);
*
*   Needs:
*       x:      X position of the place to start writing.
*       y:      Y position of the place to start writing.
*       h:      Hour of the day.
*       m:      Minute of the Day.
*       s:      Seconds of the Day.
*       day:    Day of the week.
*       dd:     Current day.
*       mm:     Current Month.
*       yr:     Current year.
*       ampm:   boolean, false for 12 hour day (Non military Time), true for military time.
*
*   Returns:
*       Nothing.   
***************************************************************************************************************/
void drawPrintTime(uint16_t x, uint16_t y, uint8_t h, uint8_t m, uint8_t s, uint8_t day, int dd, int mm, int yr, bool ampm)
{
    // First lets clear the previous date, time, time zone, and day of the week.
    // The backround color is black which blanks out the previous text.
    if ( (itsMidnight == true) || (finishedPreferences == true) || startUp == true || colorChangeOccured == true )
        {
            tft.setCursor( x - (Xsize * 2) , YLINE18);  // Step down to the bottom to clear the Day.
            tft.print(F("            "));  // Clear the line (12 spaces) from the previous day of the week.
        }

    // Clear the previous date info from the tft screen depending on how many digits there are.
    if ( (dd < 10) && (mm < 10) )
        {
            tft.setCursor ( ( x + (fontXsize) ), YLINE12 );  // Set cursor to center the date on screen.
            tft.print("        ");  // Clear the line (8 spaces) from the previous date.
        }
    else if ( (dd < 10) && (mm >= 10) )
        {
            tft.setCursor ( ( x + (fontXsize / 2) ), YLINE12 );  // Set cursor to center the date on screen.
            tft.print("         ");  // Clear the line (9 spaces) from the previous date.
        }
    else
        {
            tft.setCursor ( x, YLINE12 );  // Set cursor to center the date on screen.
            tft.print("          ");  // Clear the line (10 spaces) from the previous date.
        }

    tft.setCursor (x + fontXsize, YLINE7);  // Step up four lines to clear the old time.
    tft.print("        ");  // Clear the line (8 spaces) from the previous time.

    tft.setCursor ( ( x + ( (fontXsize * 2) + (fontXsize / 2) ) ), YLINE8 );  // Step up 3 lines to clear the time zone.
    tft.print("     ");  // Clear the line (5 spaces) from the previous time zone.
    

    // Now set the backround color to transparent with the correct color of text.
    if (nightTimeFlag == false)
        {
            tft.setTextColor( WHITE, BLACK);    
        }
    else
        {
            tft.setTextColor(RED, BLACK);
        }

    // Lets print the date:
    // First move the cursor so the date is centered in the clock face.
    if ( (dd < 10) && (mm < 10) )
        {
            tft.setCursor ( ( x + fontXsize ), YLINE12 );  // Set cursor to center the date on screen.
        }
    else if ( (dd < 10) && (mm >= 10) )
        {
            tft.setCursor ( ( x + (fontXsize / 2) ), YLINE12 );  // Set cursor to center the date on screen.
        }
    else
        {
            tft.setCursor ( x, YLINE12 );  // Set cursor to center the date on screen.
        }
    // Now that the cursor is located correctly now print the date on the tft screen.
    tft.print(mm);
    tft.write('/');
    tft.print(dd);
    tft.write('/');
    tft.print(yr);

    // Now lets print the time in 24 hr format.
    tft.setCursor (x + fontXsize, YLINE7);
    if (ampm == true)
        {
            if (h > 12)
                {
                    if (h < 22) tft.print('0');
                    tft.print (h - 12);
                }
            else
                {
                    if (h < 10) tft.print('0');
                    tft.print (h);
                }
        }
    else
        {
            if (h < 10) tft.print('0');
            tft.print (h);
        }
    
    tft.print (':');
    if (m < 10) tft.print('0');
    tft.print (m);
    tft.print (':');
    if (s < 10) tft.print('0');
    tft.print (s);
    
    if (ampm == true)
        {
            if (h > 12)
                {
                    tft.print(" pm");
                }
            else
                {
                    tft.print (" am");
                }
        }
    
    // Now lets print the time zone.
    
    #if defined (DEBUG51)
        Serial.print(F("This is the drawPrintTime Sub. This is the size of the tcr -> abbrev: "));
        Serial.println(sizeof(tcr -> abbrev), DEC);
    #endif

    tft.setCursor ( ( x + ( Xsize * 2 ) ),YLINE8 );
    tft.print(tcr -> abbrev);
    

    // Now let us print the day of the week at the bottome row of the screen.
    if ( (itsMidnight == true) || (finishedPreferences == true) || startUp == true || colorChangeOccured == true )
        {
            // Now lets print the day of the week (Sunday -> Saturday)
            switch (day)  // Day can be 1 -> 7 inclusive.
                {
                    case 0:  // This means the day of the week was not initialized.
                        tft.setCursor( x , YLINE18 );  // Step down to the bottom to print the Day.
                        tft.print(F("Bad Day"));  // Clear the line (9 spaces) first to remove the remnants from previous print.
                        break;
            
                    case 1:  // This is Sunday (6 Characters)
                        tft.setCursor( x + ( ( Xsize / 2 ) ) , YLINE18 );  // Step down to the bottom to print the Day.
                        tft.print(F("Sunday"));
                        break;
            
                    case 2:  // This is Monday (6 Characters)
                        tft.setCursor( x + ( ( Xsize / 2 ) ) , YLINE18 );
                        tft.print(F("Monday"));
                        break;
            
                    case 3:  // This is Tuesday (7 Characters)
                        tft.setCursor( (x + ( Xsize / 2 ) ) , YLINE18 );
                        tft.print(F("Tuesday"));
                        break;
            
                    case 4:  // This is Wednesday (9 Characters)
                        tft.setCursor( x - (Xsize +( Xsize / 2 ) ) , YLINE18 );
                        tft.print(F("Wednesday"));
                        break;
            
                    case 5:  // This is Thursday (8 Characters)
                        tft.setCursor( x - ( Xsize / 2 ) , YLINE18 );
                        tft.print(F("Thursday"));
                        break;
            
                    case 6:  // This is Friday (6 Characters)
                        tft.setCursor( x + ( ( Xsize / 2 ) ) , YLINE18 );
                        tft.print(F("Friday"));
                        break;
            
                    case 7:  // This is Saturday (8 Characters)
                        tft.setCursor( x - ( Xsize / 2 ) , YLINE18 );
                        tft.print(F("Saturday"));
                        break;
            
                    default:
                        tft.setCursor( x , YLINE18 );  // Step down to the bottom to print the Day.
                        tft.print(F("Bad Day"));  // Clear the line (9 spaces) first to remove the remnants from previous print.
                        break;
                }
            itsMidnight = false;  // It is midnight only for 1 second after that the date and day do not change until the next midnight.
            finishedPreferences = false;  // We have used this flag so do not need it until another preference is set.
            startUp = false;  // We are finished with this flags after the initial startup.
            colorChangeOccured = false;  // We are finished with this flag after the text color changed.
        }

    // Now lets return to the normal color text and backround (BLACK).
    if (nightTimeFlag == false)
        {
            tft.setTextColor( WHITE, BLACK);    
        }
    else
        {
            tft.setTextColor(RED, BLACK);
        }
    
}


/***************************************************************************************************************
*       This function prints a Red or Green Dot just below the 12 of the Clock Face on the TFT Screen.
*       This indicates whether or not the RTC clock has been set to UTC from the Gps
*   Needs:
*       Xpos - The X position on the TFT which is the center of the Dot.
*       Ypos - The Y position on the TFT which is the center of the Dot.
*       dotColor - The color of the Dot
*
*   Returns:
*       Nothing
***************************************************************************************************************/
void printUTCStatusDotOnTFT(uint16_t xPos, uint16_t yPos, uint16_t dotColor )
{
    tft.fillCircle(xPos, yPos, 6, dotColor);
}

/*********************************************************************************************************************
*   This Subroutine prints the number of spaces you specify to the Serial Port.
*   Needs:
*       num        : The number of spaces you specify.
*   Returns:
*       Nothing
**********************************************************************************************************************/
void printSpaces(int num)
    {
        for (int i=0; i < num; i++)
            {
                Serial.print(" ");
            }
    }


/*********************************************************************************************************************
*   This Subroutine prints the Time and Date to the Serial Port.
*   Needs:
*       tm        : (DateTimeFields) type of struct. (Not to be confused with a (tmElements_t) type of struct)
*   Returns:
*       Nothing
**********************************************************************************************************************/
void printTime(const DateTimeFields tm)
    {
        Serial.println("");  // Move to next line.

        const char *months[12] = 
            {
                "January","February","March","April","May","June",
                "July","August","September","October","November","December"
            };
            
        if (tm.hour < 10)
            {
                Serial.print('0');
            }

        Serial.print(tm.hour);
        Serial.print(':');

        if (tm.min < 10)
            {
                Serial.print('0');
            }

        Serial.print(tm.min);
        Serial.print(":");

        if (tm.sec < 10)
            {
                Serial.print('0');
            }
        Serial.print(tm.sec);

        Serial.print("  ");
        Serial.print(tm.mon < 12 ? months[tm.mon] : "???");
        Serial.print(" ");
        Serial.print(tm.mday);
        Serial.print(", ");
        Serial.print(tm.year + 1900);
        Serial.print("  ");
            // Now lets print the day of the week (Sunday -> Saturday)
        switch (tm.wday) // Day can be 0 -> 6 inclusive.
            {
                case 0: // This is Sunday (6 Characters).
                    Serial.print("Sunday");
                    break;

                case 1: // This is Monday (6 Characters)
                    Serial.print("Monday");
                    break;

                case 2: // This is Tuesday (7 Characters)
                    Serial.print("Tuesday");
                    break;

                case 3: // This is Wednesday (9 Characters)
                    Serial.print("Wednesday");
                    break;

                case 4: // This is Thursday (8 Characters)
                    Serial.print("Thursday");
                    break;

                case 5: // This is Friday (6 Characters)
                    Serial.print("Friday");
                    break;

                case 6: // This is Saturday (8 Characters)
                    Serial.print("Saturday");
                    break;

                case 7: // This is a Bad Day (7 Characters)
                    Serial.print("Bad Day");
                    break;

                default:
                    Serial.print("Bad Day");
                    break;
            }
        Serial.print("\n");
    }


/// Utility function for digital clock display: prints leading 0 if necessary.
String twoDigits(int digits)
    {
        if(digits < 10)
            {
                String i = '0'+String(digits);
                return i;
            }
        else
            {
                return String(digits);
            }
    }


/*********************************************************************************************************************
*   This is the Display the INA226 Voltage, Current, and Power sensor data to the TFT.
*   Needs:
*       Nothing.
*   Returns:
*       Nothing.
**********************************************************************************************************************/
void printINA226VAP(void)
    {
        clearTFTSensorData(XLEFT, YMIDDLE - (8 * fontYsize), (fontXsize * 30), (fontYsize * 8) );  // Clear previous INA226 data from TFT.

        if ( WIVSensor.isConversionReady() )
            {
                INASensorBusVoltage = WIVSensor.getBusVoltage();  // Get Sensor Voltage reading from INA226.
                
                INASensorShuntVoltage = WIVSensor.getShuntVoltage();  // Get Sensor Shunt Voltage reading from INA226.

                if ( (INASensorShuntVoltage < 1.0f) && (INASensorShuntVoltage > 0.000999f))
                    {
                        INASensorShuntVoltage = WIVSensor.getShuntVoltage_mV();
                        ShuntVoltagemV = true;
                    }
                else if (INASensorShuntVoltage < 0.000999f)
                    {
                        INASensorShuntVoltage = WIVSensor.getShuntVoltage_uV();
                        ShuntVoltageuV = true;
                    }
                else
                    {
                        ShuntVoltageV = true;
                    }

                INASensorCurrent = WIVSensor.getCurrent();  // Get Sensor Current reading from INA226.

                if ( (INASensorCurrent < 1.0f) && (INASensorCurrent > 0.000999f) )
                    {
                        INASensorCurrent = WIVSensor.getCurrent_mA();
                        SensorCurrentmA = true;
                    }
                else if (INASensorCurrent < 0.000999f)
                    {
                        INASensorCurrent = WIVSensor.getCurrent_uA();
                        SensorCurrentuA = true;
                    }
                else
                    {
                        SensorCurrentA = true;
                    }

                INASensorPower = WIVSensor.getPower();  // Get Sensor Power reading from INA226.

                if ( (INASensorPower < 1.0f) && (INASensorPower > 0.000999f) )
                    {
                        INASensorPower = WIVSensor.getPower_mW();
                        SensorPowermW = true;
                    }
                else if (INASensorPower < 0.000999f)
                    {
                        INASensorPower = WIVSensor.getPower_uW();
                        SensorPoweruW = true;
                    }
                else
                    {
                        SensorPowerW = true;
                    }

                #if defined(DEBUG_DISPLAY_INA226_DATA)
                    Serial.printf("INA226 Bus Voltage Reading: %4.3f in Volts\n", INASensorBusVoltage);
                #endif

                tft.setCursor(XLEFT, YMIDDLE - (4 * fontYsize));
                tft.printf("12V Bus: %4.2f V", INASensorBusVoltage);

                if (ShuntVoltageV == true)
                    {
                        #if defined(DEBUG_DISPLAY_INA226_DATA)
                            Serial.printf("INA226 Shunt Voltage Reading: %4.3f Volts\n", INASensorShuntVoltage);
                        #endif
                        tft.setCursor(XLEFT, YMIDDLE - (2 * fontYsize));
                        tft.printf("Shunt: %4.3f V", INASensorShuntVoltage);
                        ShuntVoltageV = false;
                    }
                else if (ShuntVoltagemV == true)
                    {
                        #if defined(DEBUG_DISPLAY_INA226_DATA)
                            Serial.printf("INA226 Shunt Voltage Reading: %4.2f mVolts...\n", INASensorShuntVoltage);
                        #endif
                        tft.setCursor(XLEFT, YMIDDLE - (2 * fontYsize));
                        tft.printf("Shunt: %4.2f mV", INASensorShuntVoltage);
                        ShuntVoltagemV = false;
                    }
                else if (ShuntVoltageuV ==true)
                    {
                        #if defined(DEBUG_DISPLAY_INA226_DATA)
                            Serial.printf("INA226 Shunt Voltage Reading: %4.2f uVolts...\n", INASensorShuntVoltage);
                        #endif
                        tft.setCursor(XLEFT, YMIDDLE - (2 * fontYsize));
                        tft.printf("Shunt: %4.2f uV", INASensorShuntVoltage);
                        ShuntVoltageuV = false;
                    }
                else
                    {
                        #if defined(DEBUG_DISPLAY_INA226_DATA)
                            Serial.println("OOPS, something went wrong with the Shunt voltage reading...\n");
                        #endif
                        tft.setCursor(XLEFT, YMIDDLE - (2 * fontYsize));
                        tft.print("Error Shunt");
                    }
                    
                if (SensorCurrentA == true)
                    {
                        #if defined(DEBUG_DISPLAY_INA226_DATA)
                            Serial.printf("INA226 Current Reading: %4.3f Amps\n", INASensorCurrent);
                        #endif
                        tft.setCursor(XLEFT, YMIDDLE);
                        tft.printf("12V Current: %4.3f A", INASensorCurrent);
                        SensorCurrentA = false;
                    }
                else if (SensorCurrentmA == true)
                    {
                        #if defined(DEBUG_DISPLAY_INA226_DATA)
                            Serial.printf("INA226 Current Reading: %4.2f mAmps...\n", INASensorCurrent);
                        #endif
                        tft.setCursor(XLEFT, YMIDDLE);
                        tft.printf("12V Current: %4.2f mA", INASensorCurrent);
                        SensorCurrentmA = false;
                    }
                else if (SensorCurrentuA == true)
                    {
                        #if defined(DEBUG_DISPLAY_INA226_DATA)
                            Serial.printf("INA226 Current Reading: %4.2f uAmps...\n", INASensorCurrent);
                        #endif
                        tft.setCursor(XLEFT, YMIDDLE);
                        tft.printf("12V Current: %4.2f uA", INASensorCurrent);
                        SensorCurrentuA = false;
                    }
                else
                    {
                        #if defined(DEBUG_DISPLAY_INA226_DATA)
                            Serial.println("OOPS, something went wrong with the Sensor Current reading...\n");
                        #endif
                        tft.setCursor(XLEFT, YMIDDLE);
                        tft.print("Error Current");
                    }
                

                if (SensorPowerW == true)
                    {
                        #if defined(DEBUG_DISPLAY_INA226_DATA)
                            Serial.printf("INA226 Power Reading: %4.3f Watts\n\n", INASensorPower);
                        #endif
                        tft.setCursor(XLEFT, YMIDDLE + (2 * fontYsize));
                        tft.printf("12V Power: %4.3f W", INASensorPower);
                        SensorPowerW = false;
                    }
                else if (SensorPowermW == true)
                    {
                        #if defined(DEBUG_DISPLAY_INA226_DATA)
                            Serial.printf("INA226 Power Reading: %4.2f mWatts...\n\n", INASensorPower);
                        #endif
                        tft.setCursor(XLEFT, YMIDDLE + (2 * fontYsize));
                        tft.printf("12V Power: %4.2f mW", INASensorPower);
                        SensorPowermW = false;
                    }
                else if (SensorPoweruW == true)
                    {
                        #if defined(DEBUG_DISPLAY_INA226_DATA)
                            Serial.printf("INA226 Power Reading: %4.2f uWatts...\n\n", INASensorPower);
                        #endif
                        tft.setCursor(XLEFT, YMIDDLE + (2 * fontYsize));
                        tft.printf("12V Power: %4.2f uW", INASensorPower);
                        SensorPoweruW = false;
                    }
                else
                    {
                        #if defined(DEBUG_DISPLAY_INA226_DATA)
                            Serial.println("OOPS, something went wrong with the Sensor Power reading...\n\n");
                        #endif
                        tft.print("Error Power");
                    }
            }
        else
            {
                #if defined(DEBUG_DISPLAY_INA226_DATA)
                    Serial.println("INA226 conversion is not ready...\n");        
                #endif
                tft.print("Conv not ready");
            }
    }


/*******************************************************************************************************************************************
*  This sub Decodes the gestures of the touch screen panel.
*    Needs:
*       FT5xx6_Gestures_TypeDef Enumerator = gesture.
*   Returns:
*       Nothing.
 ******************************************************************************************************************************************/
void gestureDecoder( FT5xx6_Gestures_TypeDef gesture)
    {
        switch(gesture)
            {
                case FT5xx6_GEST_ID_NO_GESTURE : Serial.print("NO_GESTURE"); break;
                case FT5xx6_GEST_ID_MOVE_UP : Serial.print("MOVE_UP"); break;
                case FT5xx6_GEST_ID_MOVE_LEFT : Serial.print("MOVE_LEFT"); break;
                case FT5xx6_GEST_ID_MOVE_DOWN : Serial.print("MOVE_DOWN"); break;
                case FT5xx6_GEST_ID_MOVE_RIGHT : Serial.print("MOVE_RIGHT"); break;
                case FT5xx6_GEST_ID_ZOOM_IN : Serial.print("ZOOM_IN"); break;
                case FT5xx6_GEST_ID_ZOOM_OUT : Serial.print("ZOOM_OUT"); break;

                default : Serial.print("Unknown gesture");      break;
            }
    }


/*******************************************************************************************************************************************
*  This sub prints the Sunrise and the Sunset times to the top center of the TFT.
*  It runs at startup and at midnight when the day changes.
*    Needs:
*       Nothing.
*   Returns:
*       Nothing.
 ******************************************************************************************************************************************/
void printSunriseSunsetToTFT(void)
    {
        #if defined(DEBUGSUNRISESUNSETSUB)
            Serial.println("\nThis is the print Sunrise Sunset Sub...");
        #endif

    	//clearTFTSensorData(XMIDDLE - ( Xsize * 10 ), YTOP, ( Xsize * 22 ), Ysize );  // Clear the previous text and numbers from the Sunrise, Sunset numbers.
        tft.setTextCursor(XMIDDLE - ( Xsize * 10 ), YTOP);  // Set cursor to top, Middle minus 10 characters.
        tft.setTextColor(YELLOW, BLACK);  // Set the text color to Yellow with black backround.

        tft.printf("Sunrise at %d:%2.2d,", (sunrise / 60), sunrise % 60);
        tft.setTextColor(LIGHTORANGE, BLACK);  // Set the text color to Light Red with black backround.
        tft.printf(" Sunset at %d:%2.2d PM", (sunset / 60), sunset % 60);


        if (nightTimeFlag == false)
            {
                tft.setTextColor(WHITE, BLACK);  // Return the text color to white with black backround.
            }
        else
            {
                tft.setTextColor(RED, BLACK);  // Return the text color to white with black backround.
            }
        
        #if defined(DEBUGSUNRISESUNSETSUB)
            Serial.printf("sunrise / 60 = %d, sunrise %% 60 = %2.2d, sunset / 60 = %d, sunset %% 60 = %2.2d ...\n\n", (sunrise / 60), sunrise % 60, (sunset / 60), sunset % 60);
        #endif
    }


/*******************************************************************************************************************************************
* ///  This sub sets the Latitude, Longitude, and hours offset from GMT for the Sunset class.
* ///  
* ///   Needs:
* ///       Nothing.
* ///   Returns:
* ///       Nothing.
* ///   TODO: Fix this for DST_OFFSET.
******************************************************************************************************************************************/
    void setLatLonTimeZone(void)
        {
            int8_t temp;

            LATITUDE = gpsUBXDataStruct.lat;
            ///  TODO Set the new latitude location in the EEPROM.
            LONGITUDE = gpsUBXDataStruct.lon;
            ///  TODO Set the new longitude location in the EEPROM

            temp = currentTime[0] - gpsUBXDataStruct.hour;  // ???????????
            
            if (temp > 0)
                {
                    // Difference is positive, therefore our current position is ahead or plus "temp" hours.
                    DST_OFFSET = temp;

                    #if defined(DEBUG_SET_LAT_LON_TIME)
                        Serial.printf("This is the result of currentTime[0] - gpsUBXDataStruct.hour: "), temp;
                        Serial.println("Difference is positive, therefore our current position is ahead or plus hours")
                    #endif
                }
            else if (temp < 0)
                {
                    // Difference is negative, therefore our current position is behind or minus "temp" hours.
                    temp = gpsUBXDataStruct.hour - currentTime[0];
                    DST_OFFSET = temp;

                    #if defined(DEBUG_SET_LAT_LON_TIME)
                        Serial.printf("This is the result of gpsUBXDataStruct.hour - currentTime[0]: "), temp;
                        Serial.println("Difference is negative, therefore our current position is behind or minus hours")
                    #endif
                }
            else
                {
                    #if defined(DEBUG_SET_LAT_LON_TIME)
                        Serial.printf("This is the result of currentTime[0] - gpsUBXDataStruct.hour: "), temp;
                        Serial.println("There is no difference, therefore we are in the same time zone as GMT")
                    #endif
                    DST_OFFSET = 0;
                }
        }


/*******************************************************************************************************************************************
*  This sub gets the GPS coordintes from the GPS, (if the data is valid), otherwise it uses the default and sends to the
*  sunset Class for sunrise/sunset calcs.
*  Set our position and a default timezone value
*    Needs:
*       Nothing.
*   Returns:
*       Nothing.
 ******************************************************************************************************************************************/
void getSunriseSunset(void)
    {
        #if defined(DEBUGSUNRISESUNSETSUB)
            uint32_t beginMicros;
        #endif

        #if defined(DEBUGSUNRISESUNSETSUB)
            Serial.println("\nThis is the getSunriseSunset Sub...");
        #endif

        // GPS coordinates are not valid, so use the defaults.
        sun.setPosition(LATITUDE, LONGITUDE, DST_OFFSET );  // We could use the Time Change Rule struct to get DST_OFFSET.
        sun.setTZOffset( DST_OFFSET );  // We could use the Time Change Rule struct to get DST_OFFSET.
        #if defined(DEBUGSUNRISESUNSETSUB)
            Serial.println("Using default Latitude, longitude, and DST_OFFSET offset...");
            Serial.printf("This is the latitude = %3.6f, This is the longitude = %3.6f, This is the DST hours offset = %d...\n", LATITUDE, LONGITUDE, DST_OFFSET);
        #endif
            

        #if defined(DEBUGSUNRISESUNSETSUB)
            Serial.printf("This is the day of the month = %d, This is the Month = %d, This is the Year = %d...\n", currentDate[0], currentDate[1], currentDate[2]);
        #endif
        sun.setCurrentDate(currentDate[2], currentDate[1], currentDate[0]);

        // Lets get the sunrise and sunset times using the default values.

        #if defined(DEBUGSUNRISESUNSETSUB)
            beginMicros = micros();
        #endif
        sunrise = static_cast<int>(sun.calcSunrise());
        #if defined(DEBUGSUNRISESUNSETSUB)
            Serial.printf("Sunrise calculation time = %ld Microseconds...\n", (micros() - beginMicros) );
        #endif

        #if defined(DEBUGSUNRISESUNSETSUB)
            beginMicros = micros();
        #endif
        sunset = static_cast<int>(sun.calcSunset());
        #if defined(DEBUGSUNRISESUNSETSUB)
            Serial.printf("Sunset calculation time = %ld Microeconds...\n", (micros() - beginMicros) );
        #endif

        #if defined(DEBUGSUNRISESUNSETSUB)
            Serial.printf("This is the sunrise for today = %d:%2.2d, This is the sunset for today = %d:%2.2d...\n", (sunrise / 60), (sunrise % 60), (sunset / 60), (sunset % 60));
        #endif

        civilsunrise = sun.calcCivilSunrise();
        civilsunset = sun.calcCivilSunset();
        #if defined(DEBUGSUNRISESUNSETSUB)
            Serial.printf("This is the civil sunrise in Minutes Past Midnight for today = %f, This is the civil sunset in Minutes Past Midnight for today = %f...\n", civilsunrise, civilsunset);
        #endif

        nauticalsunrise = sun.calcNauticalSunrise();
        nauticalsunset = sun.calcNauticalSunset();
        #if defined(DEBUGSUNRISESUNSETSUB)
            Serial.printf("This is the nautical sunrise in Minutes Past Midnight for today = %f, This is the nautical sunset in Minutes Past Midnight for today = %f...\n", nauticalsunrise, nauticalsunset);
        #endif

        astrosunrise = sun.calcAstronomicalSunrise();
        astrosunset = sun.calcAstronomicalSunset();
        #if defined(DEBUGSUNRISESUNSETSUB)
            Serial.printf("This is the astro sunrise in Minutes Past Midnight for today = %f, This is the astro sunset in Minutes Past Midnight for today = %f...\n", astrosunrise, astrosunset);
        #endif

        customsunrise = sun.calcCustomSunrise(90.0);
        customsunset = sun.calcCustomSunset(90.0);
        #if defined(DEBUGSUNRISESUNSETSUB)
            Serial.printf("This is the custom sunrise in Minutes Past Midnight for today = %f, This is the custom sunset in Minutes Past Midnight for today = %f...\n\n", customsunrise, customsunset);
        #endif

    }


// This function is the Interrupt Service Routine (ISR) for the touch Panel specifically. 
void touchPanelISR( void )
    {
        touchPanel.interrupt();  // Sets the new_data flag in the touchPanel class.
        asm volatile ("dsb":::"memory");
        //Serial.println("touchPanel ISR fired");
        TPtouched = true;
    }

/*********************************************************************************************************************
 *   This is the GPS .5 second interrupt routine, it is called by an interrupt on pin 30 from the GPS Module yellow wire.
 *
 *
 *   Time Pulse Parameters - Frequency
 *
 *   This example shows how to change the time pulse parameters and configure the TIMEPULSE (PPS)
 *   pin to produce a 1kHz squarewave
 *
 *   Hardware Connections:  Serial 7
 *
 *
 *   SFE_UBLOX_GNSS myGNSS;
 *
 *   void setup()
 *       {
 *           Serial.begin(115200);
 *           while (!Serial); // Wait for user to open terminal
 *           Serial.println(F("SparkFun u-blox Example"));
 *
 *           Wire.begin();
 *
 *           // myGNSS.enableDebugging(); // Uncomment this line to enable debug messages
 *
 *           if (myGNSS.begin() == false) // Connect to the u-blox module using Wire port
 *               {
 *                   Serial.println(F("u-blox GNSS not detected at default I2C address. Please check wiring. Freezing."));
 *                   while (1)
 *                       ;
 *               }
 *
 *           myGNSS.setI2COutput(COM_TYPE_UBX); // Set the I2C port to output UBX only (turn off NMEA noise)
 *
 *           // Create storage for the time pulse parameters
 *           UBX_CFG_TP5_data_t timePulseParameters;
 *
 *           // Get the time pulse parameters
 *           if (myGNSS.getTimePulseParameters(&timePulseParameters) == false)
 *               {
 *                   Serial.println(F("getTimePulseParameters failed! Freezing..."));
 *                   while (1)
 *                       ; // Do nothing more
 *               }
 *
 *           // Print the CFG TP5 version
 *           Serial.print(F("UBX_CFG_TP5 version: "));
 *           Serial.println(timePulseParameters.version);
 *
 *           timePulseParameters.tpIdx = 0; // Select the TIMEPULSE pin
 *           // timePulseParameters.tpIdx = 1; // Or we could select the TIMEPULSE2 pin instead, if the module has one
 *
 *           // We can configure the time pulse pin to produce a defined frequency or period
 *           // Here is how to set the frequency:
 *
 *           // While the module is _locking_ to GNSS time, make it generate 2kHz
 *           timePulseParameters.freqPeriod = 2000;          // Set the frequency/period to 2000Hz
 *           timePulseParameters.pulseLenRatio = 0x55555555; // Set the pulse ratio to 1/3 * 2^32 to produce 33:67 mark:space
 *
 *           // When the module is _locked_ to GNSS time, make it generate 1kHz
 *           timePulseParameters.freqPeriodLock = 1000;          // Set the frequency/period to 1000Hz
 *           timePulseParameters.pulseLenRatioLock = 0x80000000; // Set the pulse ratio to 1/2 * 2^32 to produce 50:50 mark:space
 *
 *           timePulseParameters.flags.bits.active = 1;         // Make sure the active flag is set to enable the time pulse. (Set to 0 to disable.)
 *           timePulseParameters.flags.bits.lockedOtherSet = 1; // Tell the module to use freqPeriod while locking and freqPeriodLock when locked to GNSS time
 *           timePulseParameters.flags.bits.isFreq = 1;         // Tell the module that we want to set the frequency (not the period)
 *           timePulseParameters.flags.bits.isLength = 0;       // Tell the module that pulseLenRatio is a ratio / duty cycle (* 2^-32) - not a length (in us)
 *           timePulseParameters.flags.bits.polarity = 1;       // Tell the module that we want the rising edge at the top of second. (Set to 0 for falling edge.)
 *
 *           // Now set the time pulse parameters
 *           if (myGNSS.setTimePulseParameters(&timePulseParameters) == false)
 *               {
 *                   Serial.println(F("setTimePulseParameters failed!"));
 *               }
 *           else
 *               {
 *                   Serial.println(F("Success!"));
 *               }
 *       }
 *
 *   void loop()
 *       {
 *           // Nothing to do here
 *       }
 *
 * Needs : *Nothing
 * Returns : *Nothing
 **********************************************************************************************************************/
/// To Use the GPS interrupt, set the USINGGPSINTERRUPT flag in the TestingTFT.h file true.

#if defined(USINGGPSINTERRUPT)
    void GPSInterrupt(void)
        {
            gpsTimePulseStartMicros = ARM_DWT_CYCCNT; // Capture the time in Microseconds of the interrupt received on pin 30.
            gpsInterruptOccurred = true;
            // Serial.print(".");
            asm volatile("dsb" ::: "memory"); // Make sure the hardware resets before we continue.
        }
#endif


#if defined(TSL2561_INSTALLED)
    /*********************************************************************************************************************
    *   This Sub takes many light readings from the Lux Sensor (TSL2561), auto scale them, converts to LUX and prints to USB.
    *   Needs:
    *       Nothing
    *   Returns:
    *       Nothing
    **********************************************************************************************************************/
    void testLuxSensorGains(void)
        {
            for( uint8_t g = 0; g < 2; g++ )
                {
                    full = 0;
                    ir = 0;
                    milliLux = 0;

                    gain = g;
                    for( uint8_t e = 0; e < 3; e++ )
                        {
                            exposure = (Tsl2561::exposure_t)e;
                            LuxSensor.on();  // Turn on the Lux Sensor TSL2561.

                            LuxSensor.setSensitivity(gain, exposure);  // Set the gain (0, or 1), and exposure (0, 1, 2) into the Global LuxSensor Settings.
                            Tsl2561Util::waitNext(exposure);
                            LuxSensor.id(id);  // Get the ID from the LuxSensor settings.
                            LuxSensor.getSensitivity(gain, exposure);  // Get gain settings (0 or 1), and exposure (0, 1, 2) from Global LuxSensor settings.
                            LuxSensor.fullLuminosity(scaledFull);  // Get Full Spectrum Luminosity from the TSL2561 Sensor.
                            LuxSensor.irLuminosity(scaledIr);  // Get IR Luminosity from the TSL2561 Sensor.

                            Serial.printf("Full-Spectrum Light: %5u, IR-Spectrum Light: %5u, gain: %d, exposure: %d", scaledFull, scaledIr, gain, exposure);

                            if( Tsl2561Util::normalizedLuminosity(gain, exposure, full = scaledFull, ir = scaledIr) )
                                {
                                    if( Tsl2561Util::milliLux(full, ir, milliLux, Tsl2561::packageCS(id)) )
                                        {
                                            Serial.printf(", Full: %5lu, IR: %5lu, Lux: %5lu.%03lu\n", (unsigned long)scaledFull, (unsigned long)scaledIr, (unsigned long)milliLux/1000, (unsigned long)milliLux%1000);
                                        }
                                    else
                                        {
                                            Serial.printf(", Full: %5lu, IR: %5lu: Tsl2561Util::milliLux() Error Occured\n\n", (unsigned long)full, (unsigned long)ir);
                                        }
                                    }
                            else
                                {
                                    Serial.printf(", Full: %5lu, IR: %5lu: Tsl2561Util::normalizedLuminosity() Error Occured\n\n", (unsigned long)full, (unsigned long)ir);
                                }

                            LuxSensor.off();  // Turn off the Lux Sensor TSL2561.
                        }
                }
        }


    /*********************************************************************************************************************
    *   This Sub takes light readings from the Lux Sensor (TSL2561), auto scales it, converts to LUX.
    *   Needs:
    *       Nothing
    *   Returns:
    *       Pass:   true.
    *       Fail:   False.
    **********************************************************************************************************************/
    bool takeLuxSensorReading(void)
        {
            SensorStruct.TSL2561DataValid = false;
            #if defined(DEBUG_SENSORREADINGS_TSL2561)
                Serial.println(F("\nMain Loop - Beginning TSL2561 Code..."));

                Serial.print(F("The Lux Sensor Gain setting is: "));
                Serial.println(gain);
                Serial.print(F("The Lux Sensor Exposure setting is: "));
                Serial.println(exposure);
                Serial.println(F("Now taking a reading from the Lux Sensor"));
            #endif

            LuxSensor.on();  // Turn on the Lux Sensor TSL2561.
            LuxSensor.setSensitivity(gain, exposure);  // Set the gain (0, or 1), and exposure (0, 1, 2) into the Global LuxSensor Settings.
            Tsl2561Util::waitNext(exposure);
            LuxSensor.id(id);  // Get the ID from the LuxSensor settings.
            LuxSensor.fullLuminosity(scaledFull);  // Get Full Spectrum Luminosity from the TSL2561 Sensor.
            LuxSensor.irLuminosity(scaledIr);  // Get IR Luminosity from the TSL2561 Sensor.

            LuxSensor.off();  // Turn off the Lux Sensor TSL2561.

            SensorStruct.TSL2561FullSpectrumLuminosity = scaledFull;
            SensorStruct.TSL2561IRLuminosity = scaledIr;
            SensorStruct.TSL2561Gain = gain;
            SensorStruct.TSL2561Exposure = exposure;

            #if defined(DEBUG_SENSORREADINGS_TSL2561)    
                Serial.print(F("These are the readings from the sensor: "));
                Serial.printf("Full-Spectrum Light: %5u, IR-Spectrum Light: %5u\n", scaledFull, scaledIr);
            #endif

            if( Tsl2561Util::normalizedLuminosity(gain, exposure, full = scaledFull, ir = scaledIr) )
                {
                    if( Tsl2561Util::milliLux(full, ir, milliLux, Tsl2561::packageCS(id)), 4 )
                        {
                            #if defined(DEBUG_SENSORREADINGS_TSL2561)
                                Serial.println(F("- Calculating lux from raw luminosity values of the Light Sensor to Lux..."));
                                Serial.printf("- Lux: %5lu.%03lu\n", (unsigned long)milliLux/1000, (unsigned long)milliLux%1000);
                            #endif
                            SensorStruct.TSL2561OutputInLux = float( ( (unsigned long)milliLux / 1000 ) + ( (unsigned long)milliLux%1000 ) );  // Change from millilux to Lux.
                            SensorStruct.TSL2561DataValid = true;
                            return true;
                        }
                    else
                        {
                            #if defined(DEBUG_SENSORREADINGS_TSL2561)
                                Serial.println(F("- Calculating lux from raw luminosity values of the Light Sensor to Lux Failed..."));
                                Serial.printf("- Lux: %5lu.%03lu\n", (unsigned long)milliLux/1000, (unsigned long)milliLux%1000);
                            #endif
                            SensorStruct.TSL2561DataValid = false;
                            return false;
                        }
                }
            else
                {
                    #if defined(DEBUG_SENSORREADINGS_TSL2561)
                        Serial.println(F("- Calculating Normalized Luminosity from raw luminosity values of the Light Sensor Failed..."));
                        Serial.printf(",- Full-Spectrum Light: %5lu, IR-Spectrum Light: %5lu: ", (unsigned long)full, (unsigned long)ir);
                    #endif
                    return false;
                }
        }


    /*********************************************************************************************************************
    *   This Sub prints the 4 light sensor readings on the bottom left of the TFT.
    *   Needs:
    *       Nothing
    *   Returns:
    *       Nothing
    **********************************************************************************************************************/
    void printLuxReadingsOnTFT(void)
        {
            if (SensorStruct.TSL2561DataValid == false)
                {
                    clearTFTSensorData(XLEFT, (YBOTTOM - (Ysize * 4) ), ( (Xsize * 20) ), (Ysize * 4));  // Clear the previous text and numbers from the Lux Light Sensor readings.
                    tft.setCursor(XLEFT, (YBOTTOM - (Ysize * 4)));
                    tft.print(F("Bad Light Sensor readings!"));
                }
            else
                {
                    clearTFTSensorData(XLEFT, (YBOTTOM - (Ysize * 4)), ( (Xsize * 20) ), (Ysize * 4));  // Clear the previous text and numbers from the Lux Light Sensor readings.
                    tft.setCursor(XLEFT, (YBOTTOM - (Ysize * 4)));
                    tft.print(F("Light Sensor readings:"));
                    tft.setCursor(XLEFT, (YBOTTOM - (Ysize * 3)));
                    tft.printf("  Full-Spectrum Light: %5u\n", scaledFull);
                    tft.setCursor(XLEFT, (YBOTTOM - (Ysize * 2)));
                    tft.printf("  IR-Spectrum Light:   %5u\n", scaledIr);
                    tft.setCursor(XLEFT, (YBOTTOM - (Ysize * 1)));
                    tft.printf("  Lux: %5lu.%03lu", (unsigned long)milliLux/1000, (unsigned long)milliLux%1000);    
                }   
        }
#endif


/*********************************************************************************************************************
*   This is the 1 Second Callback subroutine, it is called by an interrupt.
*   Needs:
*       Nothing
*   Returns:
*       Nothing
**********************************************************************************************************************/
void oneSecCallback(void)
    {
        oneSecFlag = true;
        asm volatile ("dsb":::"memory");
    }


/*********************************************************************************************************************
*   This is the 5 Milli Second Callback subroutine, it is called by an interrupt.
*   Needs:
*       Nothing
*   Returns:
*       Nothing
**********************************************************************************************************************/
void fiveMSCallback(void)
    {
        fiveMSFlag = true;
        asm volatile ("dsb":::"memory");
    }


/*********************************************************************************************************************
*   This is the 100 Milli Seconds Callback subroutine, it is called by an interrupt.
*   Needs:
*       Nothing
*   Returns:
*       Nothing
**********************************************************************************************************************/
void oneHundredMSCallback(void)
    {

        oneHundredMSFlag = true;
        asm volatile ("dsb":::"memory");
    }


/*********************************************************************************************************************
*   This is the WDT (Watch Dog Timer) Callback subroutine, it is called by an interrupt.
*   Needs:
*       Nothing
*   Returns:
*       Nothing
**********************************************************************************************************************/
void WDTCallback()
    {
        #if defined(DEBUG46)
            Serial << ("FEED THE DOG SOON, OR RESET!...")  << endl;
        #endif
        asm volatile ("dsb":::"memory");
    }




/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/// System Setup routine.
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
void setup()
{
    //volatile uint8_t numberOfSeconds = 0;
    uint8_t status = 0; // initialize the hardware
    int temp = 0;

    Serial.begin(115200);

    long unsigned debug_start = millis();
    while(!Serial && ((millis() - debug_start) <= 2000UL))
        {
            yield();
        }

    #if defined(DEBUG_STARTUP_CRASHDUMP)
        if (CrashReport)
            {
                Serial.println(CrashReport);
                CrashReport.clear();
                if (!wdt.expired())
                    {
                        Serial.println(" Watchdog Timer did not cause Crash...");
                    }
                else
                    {
                        Serial.println(" Watchdog Timer caused the Crash...");
                    }
                
            }
    #endif

    #if defined(DEBUG)
        Serial.println(F("\nSetup Starting the program.."));
    #endif

    Serial.println("Project version: " + String(VERSION));  // Print Project version.
    Serial.println("Build timestamp:" + String(BUILD_TIMESTAMP));  // Print build timestamp
    Serial.println("Project Name:" + String(PROJECT_NAME));  // Print build project name

    #if defined(USINGGPS)
        Serial7.begin(9600);                                                  // Startup the Serial 7 at 9600 baud.
        Serial7.addMemoryForRead(&Serial7ReadBuffer, SERIAL7_RX_BUFFER_SIZE); //
        Serial7.clear();                                                      // Clear out any leftover data.
        delay(100);                                                           // Wait awhile for GPS to initialize.
    #endif

    #if defined(USINGGPSINTERRUPT)
        pinMode(30, INPUT_PULLUP);
        attachInterrupt(digitalPinToInterrupt(30), GPSInterrupt, FALLING);
    #endif

    /*******************************************************************************************************************
    *                                           Setup the FLIR Lepton IR Camera.
    *******************************************************************************************************************/
    //Also set all other SPI devices CS lines to Output and High here
    
    #if defined(USINGFLIRLEPTON)
        pinMode(Lepton_CS, OUTPUT);
        digitalWrite(Lepton_CS, HIGH);  // This is the disabled state.

        //Start SPI
        //TODO Choose another SPI Port for the Lepton.
        SPI1.begin();
        SPI1.setMISO(FLIR_miso);
        SPI1.setMOSI(FLIR_mosi);
        SPI1.setSCK(FLIR_sclk);

        getTemperatures();
        printValues();
        int color;

        for(int i=0;i<60;i++)
            {
                for(int j = 0; j < 80; j++)
                    {
                        color = 10 * rawValues[(i * 80) + j] - 4000;
                        tft.drawPixel(i, j, color);
                    }
            }
    #endif
    

    /*******************************************************************************************************************
    *                                           Setup the DS3231 Time Keeper IC.
    *******************************************************************************************************************/
   #if defined(DEBUG)
        Serial.println(F("\nSetting up the DS3231 Time Keeper IC..."));
    #endif

    // Start the I2C0 interface, I2C can have many devices attached to it.
    Wire2.begin();  // This is for the DS3231 Time Keeper IC, and the AT24C32 EEPROM located on the DS3231 Clock Module.
    //Wire.setClock(400000UL);  // Set clock speed for Wire 0 to 400KHz to speed up the transactions.

    #if defined(DS3231_INSTALLED)
        /*******************************************************************************************************************
        * Get current time from DS3231 and put into variables curentTime[0] (hh), [1] (mm), & [2] (ss).
        *******************************************************************************************************************/
        if (DS3231Clock.read(tm))
            {
                lastTimeSetByClock = makeTime(tm);  // Converts tmElements array into a Time_T (UNIX Time), LastTimeSetByClock is a Time_T (UNIX Time) variable.
                    
                currentTime[0]      = (tm.Hour);
                currentTime[1]      = (tm.Minute);
                currentTime[2]      = (tm.Second);
                currentDate[0]      = (tm.Day);
                currentDate[1]      = (tm.Month);
                currentDate[2]      = (tmYearToCalendar(tm.Year));
                currentDayOfWeek    = (tm.Wday);  // tmElements uses day of the week from 1 -> 7.

                    breakTime( lastTimeSetByClock, DateTimeFlds);  // This converts the UNIX Time to DateTimeFields format.
                }
            else
                {
                    if (DS3231Clock.chipPresent())
                        {
                            Serial.print(F("- The DS3231 is stopped.  Please run the SetTime"));
                            Serial.println(F(" example to initialize the time and begin running."));
                            Serial.println();
                        }
                    else
                        {
                            Serial.println(F("- DS3231 read error!  Please check the circuitry."));
                            Serial.println();
                        }
                }
            
            #if defined(DEBUG)
                Serial.println(F("- Finished setting up the DS3231 Time Keeper IC..."));
            #endif
    #endif


    #if defined(TFT8876_CTP_INSTALLED)
        /*******************************************************************************************************************
        *                                   Setup the Capacitive Touch Panel on TFT8876.
        *******************************************************************************************************************/
        pinMode(FT5316ResetPin, OUTPUT);  // This is the reset pin for the FT3316 Capacitive Touch Panel.
        digitalWrite(FT5316ResetPin, HIGH);  // Reset the FT3316 with 1 millisecond low pulse.
        digitalWrite(FT5316ResetPin, LOW);
        delay(1);
        digitalWrite(FT5316ResetPin, HIGH);

        Serial.print("Beginning the CTP Status: ");
        statusDecoder( touchPanel.begin(Wire2, FT5316IntPin, touchPanelISR) );  // To use an interrupt we need 3 arguments: Wire port, interrupt pin number, and ISR handle name
        Serial.println("\n");
    #endif

    #if defined(DS3231_INSTALLED)  // Cannot read EEPROM data if DS3231 Clock Module is not installed

        #if defined(BME680_INSTALLED)  // No sense in getting the temp offset if there is no BME680 is installed.
            /********************************************************************************************************************
             *             Get BME680 Temp Sensor Calibration Offset Data from EEPROM and put in RAM.
             * This is where the info concerning the Temp Sensor Calibration Offset in EEPROM is placed in the appropriate variables in RAM.
             * The AT24C32 has 4096 bytes of memory storage (address 0 -> 0xFFF).
             ********************************************************************************************************************/
            #if defined(DEBUG)
                Serial.println(F("\nInputting the permanent values from EEPROM to Memory..."));
            #endif

            float j = eepromMemory.readFloat(TempCalOffsetLocation);  // First 4 bytes is Temp Cal offset in float.
            #if defined(DEBUG_STARTUP_DISPLAY_EEPROM_SETTINGS)  // This is the Reading Startup Values from EEPROM debug flag.
                Serial.print(F("- Read EEPROM Memory BME680 Temp Sensor Calibration Offset, Temp Sensor Calibration Offset in Floating Point: "));
                Serial.println(j, 2);

            #endif
            if ( (j > -5.0F) && (j < 5.0F) )
                {
                    BME680Sensor.set_offset_temp(j);  // Sets the BME680 Temperature offset to number from EEPROM in degrees C.
                }
            else if (__isnanf(j))  // If the number in EEPROM is bogus set it to zero
                {
                    j = 0;  // Set the floating point number to zero.
                    eepromMemory.writeFloat(TempCalOffsetLocation, j);  // Set the Temp Sensor Offset Location to zero.
                    BME680Sensor.set_offset_temp(j);  // Sets the BME680 Temperature offset to number from EEPROM in degrees C.
                    #if defined(DEBUG_STARTUP_DISPLAY_EEPROM_SETTINGS)  // This the the Reading Startup Values from EEPROM debug flag.
                        Serial.println(F("- Read EEPROM Memory BME680 Temp Sensor Calibration Offset, Temp Sensor Calibration Offset Number is NAN!\n"));
                    #endif
                }
            else
                {
                    j = 0;  // Set the floating point number to zero.
                    eepromMemory.writeFloat(TempCalOffsetLocation, j);  // Set the Temp Sensor Offset Location to zero.
                    BME680Sensor.set_offset_temp(j);  // Sets the BME680 Temperature offset to number from EEPROM in degrees C.
                    #if defined(DEBUG_STARTUP_DISPLAY_EEPROM_SETTINGS)  // This is the Reading Startup Values from EEPROM debug flag.
                        Serial.println(F("- Read EEPROM Memory BME680 Temp Sensor Calibration Offset, Temp Sensor Calibration Offset Number is out of range!\n"));
                    #endif    
                }
        #endif  // End of #if defined(BME680_INSTALLED)

        /********************************************************************************************************************
         *                  Get Time Zone Setting from EEPROM and put in RAM.
         * This is where the info concerning the Time Zone Setting in EEPROM is placed in the appropriate variables in RAM.
         * The AT24C32 has 4096 bytes of memory storage (address 0 -> 0xFFF).
         ********************************************************************************************************************/
        uint8_t k = eepromMemory.read(TimeZoneSettingLocation);  // This is Time zone in uint8_t.
        time_t temp_t;

        #if defined(DEBUG_STARTUP_DISPLAY_EEPROM_SETTINGS)  // This the the Reading Startup Values from EEPROM debug flag.
            Serial.print(F("- Read EEPROM Memory Time Zone Setting, This is the time zone number from EEPROM: "));
            Serial.println(k);

            Serial.print(F("- Read EEPROM Memory Time Zone Setting, This is the size of the tzIndex: "));
            Serial.println( (sizeof(timezones) / 4) );  // The timezones array is an array of addresses.
        #endif
        
        if ( (k >= 0) && (k <= (sizeof(timezones) / 4) ) )  // This checks for the validity of the time zone.
            {
                tzIndex = k;
                tz = timezones[tzIndex];  // This variable is used to determine which time zone we are using.
                temp_t = ((*tz).toLocal(lastTimeSetByClock, &tcr));

                DST_OFFSET = (tcr -> offset) / 60;
                #if defined(DEBUG_STARTUP_DISPLAY_EEPROM_SETTINGS)  // This the the Reading Startup Values from EEPROM debug flag.
                    Serial.print(F("- Read EEPROM Memory Time Zone Setting, set time to: "));
                    Serial.println(tcr -> abbrev);
                    Serial.print("- Read EEPROM Memory Time Zone Setting hours offset is: ");
                    Serial.println((tcr -> offset) / 60);
                #endif
            }
        else
            {
                tz = timezones[tzIndex];  // Set the time zone to the default.
                temp_t = ((*tz).toLocal(lastTimeSetByClock, &tcr));

                DST_OFFSET = (tcr -> offset) / 60;

                #if defined(DEBUG_STARTUP_DISPLAY_EEPROM_SETTINGS)  // This the the Reading Startup Values from EEPROM debug flag.
                    Serial.print(F("\n- temp_t is: "));
                    Serial.println(temp_t);
                    
                #endif
                eepromMemory.write(TimeZoneSettingLocation, tzIndex);  // Fix number in EEPROM if its bad.
                #if defined(DEBUG_STARTUP_DISPLAY_EEPROM_SETTINGS)  // This the the Reading Startup Values from EEPROM debug flag.
                    Serial.print(F("\n- Read EEPROM Memory Time Zone Setting, EEPROM Number was not valid, setting to: "));
                    Serial.println(tcr -> abbrev);
                    Serial.print(F("- This is the Time Zone Index number: "));
                    Serial.println(tzIndex);
                    Serial.print("- This is the Time Zone hours offset is: ");
                    Serial.println((tcr -> offset) / 60);
                #endif
            }

        /********************************************************************************************************************
        *                              Get Screen Sleep Time (hour) Location from EEPROM and put in RAM.
        * This is where the info concerning the Screen Sleep Time Setting in EEPROM is placed in the appropriate variables in RAM.
        * The AT24C32 has 4096 bytes of memory storage (address 0 -> 0xFFF).
        ********************************************************************************************************************/
        uint8_t l = eepromMemory.read(SleepTimeEEPROMMemoryLocation);
        #if defined(DEBUG40)  // This the the Reading Startup Values from EEPROM debug flag.
            Serial.print(F("Read EEPROM Memory Screen Sleep Time, Screen Sleep Time: "));
            Serial.println(l);
        #endif
        if ( (l >= 0) && (l < 24) )
            {
                timeToDimTheScreen = l;
            }
        else
            {
                timeToDimTheScreen = 22;  // If the number stored in eeprom is bad, set the hour to 22.
                eepromMemory.write(SleepTimeEEPROMMemoryLocation, 22);  // Fix number in EEPROM if its bad.
            }
                
        /********************************************************************************************************************
        *                              Get Screen Wakeup Time (hour) Location from EEPROM and put in RAM.
        * This is where the info concerning the Screen Wakeup Time Setting in EEPROM is placed in the appropriate variables in RAM.
        * The AT24C32 has 4096 bytes of memory storage (address 0 -> 0xFFF).
        ********************************************************************************************************************/
        uint8_t m = eepromMemory.read(WakeTimeEEPROMMemoryLocation);
        #if defined(DEBUG40)  // This the the Reading Startup Values from EEPROM debug flag.
            Serial.print(F("Read EEPROM Memory Screen Wakeup Time, Screen Wakeup Time: "));
            Serial.println(m);
        #endif
        if (m == timeToDimTheScreen)
            {
                TimeToWakeTheScreen = 8;  // If the number stored in eeprom is the same as the Sleep Time, set the hour to 8.
                eepromMemory.write(WakeTimeEEPROMMemoryLocation, 8);  // Fix number in EEPROM if its bad.
            }
        else if ( (m >= 0) && (m < 24) )  // Compare Wake time to sleep time.
            {
                TimeToWakeTheScreen = m;
            }
        else
            {
                TimeToWakeTheScreen = 8;  // If the number stored in eeprom is bad, set the hour to 8.
                eepromMemory.write(WakeTimeEEPROMMemoryLocation, 8);  // Fix number in EEPROM if its bad.
            }
                
        /********************************************************************************************************************
        *                              Get Day Time Screen Brightness Location from EEPROM and put in RAM.
        * This is where the info concerning the Day Time Screen Brightness Setting in EEPROM is placed in the appropriate variables in RAM.
        * The AT24C32 has 4096 bytes of memory storage (address 0 -> 0xFFF).
        ********************************************************************************************************************/
        uint8_t n = eepromMemory.read(DayTimeScreenIntensityEEPROMMemoryLocation);  // First byte is the Day Time Screen Brightness byte.
        #if defined(DEBUG40)  // This the the Reading Startup Values from EEPROM debug flag.
            Serial.print(F("Read EEPROM Memory Day Time Screen Brightness, Day Time Screen Brightness: "));
            Serial.println(n);
        #endif
        if ( (n > 0) && (n < 256) )
            {
                dayTimeScreenBrightness = n;
            }
        else
            {
                dayTimeScreenBrightness = 255;  // If the number stored in eeprom is bad, set the Screen Brightness to 255.
                eepromMemory.write(DayTimeScreenIntensityEEPROMMemoryLocation, 255);  // Fix number in EEPROM if its bad.
            }
            
        /********************************************************************************************************************
        *                      Get Night Time Screen Brightness Location from EEPROM and put in RAM.
        * This is where the info concerning the Night Time Screen Brightness Setting in EEPROM is placed in the appropriate variables in RAM.
        * The AT24C32 has 4096 bytes of memory storage (address 0 -> 0xFFF).
        ********************************************************************************************************************/
        uint8_t o = eepromMemory.read(NiteTimeScreenIntensityEEPROMMemoryLocation);  // First byte is the Night Time Screen Brightness byte.
        #if defined(DEBUG40)  // This the the Reading Startup Values from EEPROM debug flag.
            Serial.print(F("Read EEPROM Memory Night Time Screen Brightness, Night Time Screen Brightness: "));
            Serial.println(o);
        #endif
        if ( (o > 0) && (o < 256) )
            {
                nightTimeScreenBrightness = o;
            }
        else
            {
                nightTimeScreenBrightness = 20;  // If the number stored in eeprom is bad, set the Screen Brightness to 5.
                eepromMemory.write(NiteTimeScreenIntensityEEPROMMemoryLocation, 5);  // Fix number in EEPROM if its bad.
            }

        /********************************************************************************************************************
         *             Get Latitude Data from EEPROM and put in RAM.
         * This is where the Latitude in EEPROM is placed in the appropriate variables in RAM.
         * The AT24C32 has 4096 bytes of memory storage (address 0 -> 0xFFF).
         ********************************************************************************************************************/
        #if defined(DEBUG)
            Serial.println(F("- Inputting the Last Latitude from EEPROM to Memory..."));
        #endif

        float p = eepromMemory.readFloat(LatitudeEEPROMMemoryLocation);  // First 4 bytes is latitude in float.

        #if defined(DEBUG_STARTUP_DISPLAY_EEPROM_SETTINGS)  // This is the Reading Startup Values from EEPROM debug flag.
            Serial.print(F("- Read EEPROM Memory Latitude,in Floating Point: "));
            Serial.println(p, 6);
        #endif

        if ( (p > -90.0F) && (p < 90.0F) )
            {
                LATITUDE = p;  // Sets the Latitude from EEPROM in degrees.
            }
        else if (__isnanf(p))  // If the number in EEPROM is bogus set it to zero
            {
                p = 0;  // Set the floating point number to zero.
                eepromMemory.writeFloat(LatitudeEEPROMMemoryLocation, p);  // Set the Latitude to zero.
                LATITUDE = p;  // Sets the Latitude from EEPROM in degrees.
                #if defined(DEBUG_STARTUP_DISPLAY_EEPROM_SETTINGS)  // This the the Reading Startup Values from EEPROM debug flag.
                    Serial.println(F("- Read EEPROM Memory Latitude, Number is NAN!\n"));
                #endif
            }
        else
            {
                p = 0;  // Set the floating point number to zero.
                eepromMemory.writeFloat(LatitudeEEPROMMemoryLocation, p);  // Set the Latitude Location to zero.
                LATITUDE = p;  // Sets the Latitude from EEPROM in degrees.
                #if defined(DEBUG_STARTUP_DISPLAY_EEPROM_SETTINGS)  // This is the Reading Startup Values from EEPROM debug flag.
                    Serial.println(F("- Read EEPROM Memory Latitude, Latitude Number is out of range!\n"));
                #endif    
            }

        /********************************************************************************************************************
         *             Get Longitude Data from EEPROM and put in RAM.
         * This is where the Longitude in EEPROM is placed in the appropriate variables in RAM.
         * The AT24C32 has 4096 bytes of memory storage (address 0 -> 0xFFF).
         ********************************************************************************************************************/
        #if defined(DEBUG)
            Serial.println(F("- Inputting the Last Longitude from EEPROM to Memory..."));
        #endif

        float q = eepromMemory.readFloat(LongitudeEEPROMMemoryLocation);  // First 4 bytes is longitude in float.

        #if defined(DEBUG_STARTUP_DISPLAY_EEPROM_SETTINGS)  // This is the Reading Startup Values from EEPROM debug flag.
            Serial.print(F("- Read EEPROM Memory Longitude,in Floating Point: "));
            Serial.println(q, 6);
        #endif

        if ( (q > -180.0F) && (q < 180.0F) )
            {
                LONGITUDE = q;  // Sets the Latitude from EEPROM in degrees.
            }
        else if (__isnanf(q))  // If the number in EEPROM is bogus set it to zero
            {
                q = 0;  // Set the floating point number to zero.
                eepromMemory.writeFloat(LongitudeEEPROMMemoryLocation, q);  // Set the Longitude to zero.
                LONGITUDE = q;  // Sets the Latitude from EEPROM in degrees.
                #if defined(DEBUG_STARTUP_DISPLAY_EEPROM_SETTINGS)  // This the the Reading Startup Values from EEPROM debug flag.
                    Serial.println(F("- Read EEPROM Memory Longitude, Number is NAN!\n"));
                #endif
            }
        else
            {
                q = 0;  // Set the floating point number to zero.
                eepromMemory.writeFloat(LongitudeEEPROMMemoryLocation, q);  // Set the Longitude Location to zero.
                LONGITUDE = q;  // Sets the Latitude from EEPROM in degrees.
                #if defined(DEBUG_STARTUP_DISPLAY_EEPROM_SETTINGS)  // This is the Reading Startup Values from EEPROM debug flag.
                    Serial.println(F("- Read EEPROM Memory Longitude, Longitude Number is out of range!\n"));
                #endif    
            }

        #if defined(DEBUG)
            Serial.println(F("Setup finished EEPROM setup..\n"));
        #endif
    #endif  // end of #if defined(DS3231_INSTALLED)
 
    
    #if defined(DEBUG)
        // Display all saved settings in EEPROM.
        Serial.println("These are the Settings from EEPROM loaded:");  // 42 characters.
        //Serial.print("Rain Offset: ");
        //Serial.print(rainYearlyOffset,2);  // Total of approx 19 chars.

        Serial.print("Temp Sensor Offset Correction in Deg C: ");
        Serial.println( eepromMemory.readFloat(TempCalOffsetLocation),2 );  // Total of approx 36 chars.

        Serial.print("Time Zone: ");
        Serial.println(tcr -> abbrev);  // Total of approx 5 chars.

        Serial.print("Time of Day to Dim the TFT: ");
        Serial.println(timeToDimTheScreen);  // Total of approx 30 chars.

        Serial.print("Time of Day to Wake the TFT: ");
        Serial.println(TimeToWakeTheScreen);  // Total of approx 30 chars.

        Serial.print("TFT Day Time Brightness: ");
        Serial.println(dayTimeScreenBrightness);  // Total of approx 26 chars.

        Serial.print("TFT Night Time Brightness: ");
        Serial.println(nightTimeScreenBrightness);  // Total of approx 28chars.

        Serial.print("Latitude: ");
        Serial.println(eepromMemory.readFloat(LatitudeEEPROMMemoryLocation),6);  // Total of approx 28chars.

        Serial.print("Longitude: ");
        Serial.println(eepromMemory.readFloat(LongitudeEEPROMMemoryLocation),6);  // Total of approx 28chars.
    #endif


    /* Get our time sync started */
    /* Set our position and a default timezone value */
    sun.setPosition(LATITUDE, LONGITUDE, DST_OFFSET);
    sun.setTZOffset(DST_OFFSET);
    sun.setCurrentDate(currentDate[2], currentDate[1], currentDate[0]);

/*******************************************************************************************************************
*                                            Setup the TFT.
*******************************************************************************************************************/
    /// I'm guessing most copies of this display are using external PWM
    /// backlight control instead of the internal RA8876 PWM.
    /// Connect a Teensy pin to pin 14 on the display.
    /// Can use analogWrite() but I suggest you increase the PWM frequency first so it doesn't sing.
    pinMode(BACKLITE, OUTPUT);
    digitalWrite(BACKLITE, HIGH);

    #if defined(DEBUG)
        Serial.println(F("\nInitializing the TFT..."));
    #endif
    
    if (tft.begin(20000000UL))  // Set the SPI speed to 20MHz, If returns false SPI error with TFT.
        {
            #if defined(DEBUG)
                Serial.println(F("- TFT Inialization failed, setting noTFT = true"));
            #endif
            noTFT = true;
            
        }
    else
        {
            noTFT = false;  // TFT is present.
            #if defined(DEBUG)
                Serial.println(F("- Setting up the graphic Mode, the Font, text color, and rotation of the screen..."));
            #endif
            tft.graphicMode(true);
            tft.setTextCursor(0,0);
            //tft.setFontSize(2);  // Set internal font size to 2 (16W x 32H)
            tft.setFont(Arial_18);
            externalFont = true;
            externalFontWidth = 18;
            externalFontHeight = 36;

            tft.setTextColor( WHITE);
        
            tft.setRotation(0);
            w = tft.width() - 1;
            h = tft.height() - 1;
            fontXsize = tft.getFontWidth();  // This only works on the internal font.
            fontYsize = tft.getFontHeight();  // This only works on the internal font.

            #if defined(DEBUG)
                Serial.printf("- TFT Screen Width is: %d\n", w);
                Serial.printf("- TFT Screen Height is: %d\n", h);
                Serial.println(F("- The Font is Arial_16..."));
                Serial.printf("- TFT The internal Font Width is: %u\n", tft.getFontWidth());  // This only works on the internal font.
                Serial.printf("- TFT The internal Font Height is: %u\n", tft.getFontHeight());  // This only works on the internal font.
                Serial.printf("");
                
                Serial.printf("- TFT The External font Width is: %d\n", externalFontWidth);  // This only works on the internal font.
                Serial.printf("- TFT The External Font Height is: %d\n", externalFontHeight);  // This only works on the internal font.
            #endif

            #if defined(DEBUG)
                Serial.println(F("- Filling the TFT screen with all black (clear screen)..."));
            #endif

            tft.fillScreen(BLACK);

              
            // Display all saved settings in EEPROM for 10 seconds so we can see them.
            tft.setCursor( ( XMIDDLE - (Xsize * 21) ), YTOP, false);
            tft.print("These are the Settings from EEPROM loaded:");  // 42 characters.
            //tft.setCursor( ( XMIDDLE - (Xsize * 9) ), YLINE2, false);
            //tft.print("Rain Offset: ");
            //tft.print(rainYearlyOffset,2);  // Total of approx 19 chars.
            tft.setCursor( ( XMIDDLE - (Xsize * 18) ), YLINE3, false);
            tft.print("Temperature Offset Correction: ");
            tft.print(eepromMemory.readFloat(TempCalOffsetLocation),2);  // Total of approx 36 chars.
            tft.setCursor( ( XMIDDLE - (Xsize * 7) ), YLINE4, false);
            tft.print("Time Zone: ");
            tft.print(tcr -> abbrev);  // Total of approx 5 chars.
            tft.setCursor( ( XMIDDLE - (Xsize * 15) ), YLINE5, false);
            tft.print("Time of Day to Dim the TFT: ");
            tft.print(timeToDimTheScreen);  // Total of approx 30 chars.
            tft.setCursor( ( XMIDDLE - (Xsize * 15) ), YLINE6, false);
            tft.print("Time of Day to Wake the TFT: ");
            tft.print(TimeToWakeTheScreen);  // Total of approx 30 chars.
            tft.setCursor( ( XMIDDLE - (Xsize * 13) ), YLINE7, false);
            tft.print("TFT Day Time Brightness: ");
            tft.print(dayTimeScreenBrightness);  // Total of approx 26 chars.
            tft.setCursor( ( XMIDDLE - (Xsize * 14) ), YLINE8, false);
            tft.print("TFT Night Time Brightness: ");
            tft.print(nightTimeScreenBrightness);  // Total of approx 28chars.
            delay(10000);  // Wait 10 Seconds to actually see the results on the TFT.

            tft.fillScreen(BLACK);  // Clear the TFT screen after displaying the initial settings in EEPROM.


            #if defined(DEBUG)
                Serial.println(F("- TFT Inialization complete..."));
            #endif

            #if defined(DEBUG)
                Serial.println(F("\nDrawing the Clock Face and the Clock Hands on the TFT screen.."));
            #endif
            // Now set up the clock face:
            clockPos[0] = (tft.width() / 2);  // Clock center position in x direction (pixels).
            clockPos[1] = tft.height() / 2;  // Clock center position in y direction (pixels).
            clockPos[2] = (tft.height() / 2) - 60;  // Clock radius in pixels (600 / 2 - 60 = 240 pixels).
            
            oldPos[0] = clockPos[0];
            oldPos[1] = clockPos[1];
            oldPos[2] = clockPos[0];
            oldPos[3] = clockPos[1];
            oldPos[4] = clockPos[0];
            oldPos[5] = clockPos[1];

            drawGauge(clockPos, 0, 360, WHITE, WHITE, WHITE);  // This draws the the round clock face with the major & minor tick marks.

            /// Define array for Time in hours, minutes, and seconds: currentTime[3] = {12, 30, 0}; //hh, mm, ss
            /// Define array for Day, Month, and Year: currentDate[3] = {1, 1, 2022}; // Day, Month, Year
            drawClockHands(clockPos, currentTime, clockColors);

            #if defined(DEBUG)
                Serial.println(F("- Printing the day, date, time, and time zone on the TFT Clock Face..."));
            #endif
            
            /// Print the day, date, time, and time zone on the TFT.
            drawPrintTime(( clockPos[0] - (Xsize * 3)) , YLINE6, currentTime[0], currentTime[1], currentTime[2], currentDayOfWeek, currentDate[0], currentDate[1], currentDate[2], false);

            #if defined(DEBUG)
                Serial.println(F("Setting up the Clock on the TFT is complete...\n"));
                clearStatusLine();  // Clear any leftovers in the status line.       
                tft.printStatusLine(0,myColors[1],myColors[0],"Drew the clock face it should be in the center of the screen...");
                delay(StatuslineDisplayTime);
            #endif
        }

    /*******************************************************************************************************************
    *                                       Setup the BME680 Sensor if the BME680 is present.
    * This sensor is located on the Wire2 bus at Address 0x77, pins 24 and 25 of the Teensy4.1.
    *******************************************************************************************************************/
    #if defined(BME680_INSTALLED)           
        int numberOfSeconds = 0;

        #if defined(DEBUG_STARTUP_BME680)
            Serial.println(F("\nInitializing BME680 Temp, Humdity, Baro Pressure, and Air Quality sensor..."));
            clearStatusLine();  // Clear any leftovers in the status line.
            tft.printStatusLine(0,myColors[1],myColors[0],"Initializing BME680 Temp, Humdity, Baro Pressure, and Air Quality sensor...");
            delay(StatuslineDisplayTime);
            Serial.printf("Checking for connection status of the BME680:");
        #endif

        while ( ( (status = BME680Sensor.begin(I2C_STANDARD_MODE, 0x77,  &Wire2)) == false ) && (numberOfSeconds < 10) )
            {
                #if defined (DEBUG_STARTUP_BME680)
                    Serial.print(F("- Unable to find BME680.\n"));
                    Serial.print(F("Waiting 1 second and trying again, number of seconds waited: "));
                    Serial.println(numberOfSeconds);
                #endif
                delay(1000);
                numberOfSeconds++;
            }
               
        if (status != 0)
            {
                #if defined(DEBUG_STARTUP_BME680)
                    Serial.println(F("- Setting 16x oversampling for all sensors"));
                #endif
                BME680Sensor.setOversampling(TemperatureSensor, Oversample16);  // Use enumerated type values
                BME680Sensor.setOversampling(HumiditySensor, Oversample16);     // Use enumerated type values
                BME680Sensor.setOversampling(PressureSensor, Oversample16);     // Use enumerated type values

                #if defined(DEBUG_STARTUP_BME680)
                    Serial.println(F("- Setting IIR filter to a value of 4 samples"));
                #endif
                BME680Sensor.setIIRFilter(IIR4);  // Use enumerated type values.

                #if defined(DEBUG_STARTUP_BME680)
                    Serial.println(F("- Setting gas measurement to 320 Deg C for 150ms"));  // "°C" symbols
                #endif
                BME680Sensor.setGas(320, 150);  // 320°c for 150 milliseconds.

                #if defined(DEBUG_STARTUP_BME680)
                    Serial.println(F("Finished initializing BME680 sensor...\n"));
                    clearStatusLine();  // Clear any leftovers in the status line.
                    tft.printStatusLine(0,myColors[1],myColors[0],"Finished initializing BME680 sensor...");
                    delay(StatuslineDisplayTime);
                    #endif
                
                noBME680 = false;  // This means the BME680 is present and functioning.
            }
        else
            {
                #if defined(DEBUG_STARTUP_BME680)
                    Serial.print(F("- Tried to establish contact with the BME680 10 Times over 10 Seconds - Setting noBME680 true!\n"));
                    clearStatusLine();  // Clear any leftovers in the status line.
                    tft.printStatusLine(0,myColors[1],myColors[0],"- Tried to establish contact with the BME680 10 Times over 10 Seconds - Setting noBME680 true!...");
                    delay(StatuslineDisplayTime);
                #endif

                noBME680 = true;  // This means the BME680 is not present and non-functional.    
            }
    #endif


    /*******************************************************************************************************************
    *                     Setup TMP17 very High Accuracy Temp Sensor.
    * This sensor is located on the Wire1 bus, pins 16 and 17 of the Teensy4.1.
    * These are the possible Commands:
    *   uint8_t   isConnected() - Should return 0 if device detected, otherwise any other number means bad.          
    *   init( void (*_newDataCallback) (void) )
    *   uint16_t    update() - Returns the contents of the configuration register.
    *   softReset() - Resets the sensor to factory settings.

    *   setAlertMode(TMP117_PMODE mode)
    *       Possible Modes:
    *           THERMAL
    *           ALERT
    *           DATA
    *   setCallBack( void (*_newDataCallback)(void) ) - Set the callback function address without setting any other options.
    *   setAlertCallback( void (*allert_callback)(void), uint8_t pin ) - This sets the interrupt pin used for the CallBack.
    *   setAlertTemperature( double lowtemp, double hightemp ) - Sets the alert temperatures inside the TMP117.
    *   setConvMode( TMP117_CMODE cmode) - Sets the Conversion Mode.
    *       Possible Conversion Modes:
    *           CONTINUOUS
    *           SHUTDOWN
    *           ONESHOT
    *   setConvTime( TMP117_CONVT convtime ) - This command sets the temperature conversion time.
    *       Possile Conversion Times in Seconds:
    *           C15mS5
    *           C125mS
    *           C250mS
    *           C500mS
    *           C1S
    *           C4S
    *           C8S
    *           C16S
    *   setAveraging( TMP117_AVE ave ) - Sets the temperature averaging Mode.
    *       Possible Averaging Modes:
    *           NOAVE
    *           AVE8
    *           AVE32
    *           AVE64
    *
    *   setOffsetTemperature( double offset ) - Sets the Offset of the Temperture sensor for Calibration.
    *   setTargetTemperature( double target ) - Sets the Target Temperature.

    *   double    getTemperature() - Gets the actual latest measured Temperature from the sensor.
    *   uint16_t  getDeviceID() - Gets the Device ID burned into the internal EEPROM.
    *   uint16_t  getDeviceRev() - Gets the Device Revision number burned into the internal EEPROM.
    *   double    getOffsetTemperature() - Gets the offset temperture set for the Sensor.
    *   TMP117_ALERT getAlertType() - Gets the Alert Type generated by the sensor during the last reading.
    *       Possible Alert Types:
    *           NOALERT
    *           HIGHALERT
    *           LOWALERT
        
    *   writeEEPROM( uint16_t data, uint8_t eeprom_nr ) - Writes into the internal EEPROM of the TMP117.
    *   uint16_t  readEEPROM( uint8_t eeprom_nr ) - Reads from the internal EEPROM of the TMP117.
    *   uint16_t  readConfig() - Reads the internal 16 bit configuration register.
    *   printConfig() - Prints internal 16 bit configuration register in user readable format.
    *******************************************************************************************************************/
    #if defined(TMP117_INSTALLED)
        #if defined(DEBUG)
            Serial.println(F("\nInitializing TMP117 very High Accuracy Temp sensor..."));
            clearStatusLine();  // Clear any leftovers in the status line.
            tft.printStatusLine(0,myColors[1],myColors[0],"Initializing TMP117 very High Accuracy Temp sensor...");
            delay(StatuslineDisplayTime);
        #endif


        numberOfSeconds = 0;
        while ( ( (status = tmp117TempSen.isConnected()) != 0) && (numberOfSeconds < 10))
            {
                #if defined (DEBUG)
                    Serial.println(F("- TMP117 sensor is not responding\n"));
                    Serial << "Checking for connection status = 0, Status: " << status << endl;
                    Serial.print(F("Waiting 1 second and trying again, number of seconds waited: "));
                    Serial.println(numberOfSeconds);
                #endif
                delay(1000);
                numberOfSeconds++;
            }

        if (status == 0)
            {
                #if defined(DEBUG)
                    Serial.println(F("- Setting Convert Time to 500 milliseconds..."));
                #endif
                tmp117TempSen.setConvTime(TMP117_CONVT::C500mS);
                delayMicroseconds(10);

                #if defined(DEBUG)
                    Serial.println(F("- Setting Number of Averages to 32..."));
                #endif
                tmp117TempSen.setAveraging(TMP117_AVE::AVE32);
                delayMicroseconds(10);

                #if defined(DEBUG)
                    Serial.println(F("- Setting the Alert Mode to DATA..."));
                #endif
                tmp117TempSen.setAlertMode(TMP117_PMODE::DATA);
                delayMicroseconds(10);

                #if defined(DEBUG)
                    Serial.println(F("- Setting the Offset Temperature to 0..."));
                #endif
                tmp117TempSen.setOffsetTemperature(0);
                delayMicroseconds(10);

                #if defined(DEBUG)
                    Serial.println(F("- Setting Convert Mode to Continuous..."));
                #endif
                tmp117TempSen.setConvMode(TMP117_CMODE::CONTINUOUS);

                #if defined(DEBUG)
                    Serial.println(F("\n- Setting the Callback Function..."));
                #endif
                tmp117TempSen.setCallBack(processTMP117Data);

                #if defined(DEBUG)
                    Serial.println(F("- Finished Initializing TMP117 Temp Sensor\n"));
                    clearStatusLine();  // Clear any leftovers in the status line.
                    tft.printStatusLine(0,myColors[1],myColors[0],"- Finished Initializing TMP117 Temp Sensor...");
                    delay(StatuslineDisplayTime);
                #endif
                
                noTMP117 = false;  // This means the TMP117 is present and working.
            }
        else
            {
                #if defined(DEBUG)
                    Serial.print(F("- Tried to establish contact with the TMP117 10 Times over 10 Seconds - Setting noTMP117 true!\n"));
                    clearStatusLine();  // Clear any leftovers in the status line.
                    tft.printStatusLine(0,myColors[1],myColors[0],"- Tried to establish contact with the TMP117 10 Times over 10 Seconds - Setting noTMP117 true!...");
                    delay(StatuslineDisplayTime);
                #endif

                noTMP117 = true;  // This means the TMP117 is missing and non-functional.
            } 
    #endif


    /*******************************************************************************************************************
    *                                       Setup the TSL2561 Luminosity Sensor.
    * This sensor is located on the Wire bus address 37.
    *******************************************************************************************************************/ 
    #if defined(TSL2561_INSTALLED)

        long unsigned wait_for_LuxSensor = millis();
        uint32_t full = 0xffffffff, ir = 0xffffffff, milliLux = 0xffffffff;
        uint16_t scaledFull = 0xffff, scaledIr = 0xffff;

        #if defined(DEBUG)
        Serial.println(F("Checking for presense of the Luminosity Sensor TSL2561..."));
        #endif

        while(!LuxSensor.begin() && ((millis() - wait_for_LuxSensor) <= 5000UL))
            {
                yield();
            }

        if (!LuxSensor.begin())
            {
                #if defined(DEBUG)
                    Serial.println(F("- Lux Sensor is not responding, Check wiring..."));
                #endif

                LuxSensorPresent = false;
            }
        else
            {
                LuxSensorPresent = true;

                #if defined(DEBUG)
                    Serial.println(F("- Lux Sensor is present, Turning on the Lux Sensor..."));
                #endif

                LuxSensor.on();  // Turn on the lux sensor.
                #if defined(DEBUG)
                    showError(LuxSensor);
                #endif

                #if defined(DEBUG)
                    Serial.println(F("- Checking the Lux Sensor ID..."));
                #endif
                LuxSensor.id(id);  // Get the lux sensor ID.
                #if defined(DEBUG)
                    showError(LuxSensor);
                #endif

                #if defined(DEBUG)
                    Serial.println(F("- Testing the Lux Sensor..."));
                #endif

                test(LuxSensor);

                #if defined(DEBUG)
                    Serial.println(F("\n- Starting Tsl2561Util autogain loop..."));
                    Serial.println(F("- First get a reading..."));
                #endif

                LuxSensor.on();  // Turn on the Lux Sensor TSL2561.
                LuxSensor.setSensitivity(gain, exposure);  // Set the gain (0, or 1), and exposure (0, 1, 2) into the Global LuxSensor Settings.
                Tsl2561Util::waitNext(exposure);
                LuxSensor.id(id);  // Get the ID from the LuxSensor settings.
                LuxSensor.fullLuminosity(scaledFull);  // Get Full Spectrum Luminosity from the TSL2561 Sensor.
                LuxSensor.irLuminosity(scaledIr);  // Get IR Luminosity from the TSL2561 Sensor.

                if( Tsl2561Util::autoGain(LuxSensor, gain, exposure, scaledFull, scaledIr) )
                    {
                        if( Tsl2561Util::normalizedLuminosity(gain, exposure, full = scaledFull, ir = scaledIr) )
                            {
                                if( Tsl2561Util::milliLux(full, ir, milliLux, Tsl2561::packageCS(id), 5) )
                                    {
                                        #if defined(DEBUG_STARTUP_TSL2561)
                                            Serial.println(F("- Converting to Lux was successful, Values are:"));
                                            Serial.printf("- Tsl2561 Addr: 0x%02x, ID: 0x%02x, ScFull: %2u, ScIR: %2u, Full: %2lu, IR: %2lu, gain: %d, expo: %d, lux: %2lu.%03lu\n",
                                            LuxSensor.address(), id, scaledFull, scaledIr, (unsigned long)full, (unsigned long)ir, gain, exposure, (unsigned long)milliLux/1000, (unsigned long)milliLux%1000);
                                        #endif
                                    }
                                else
                                    {
                                        #if defined(DEBUG_STARTUP_TSL2561)
                                            Serial.println(F("- Converting to Lux was NOT successful, Input Values were:"));
                                            Serial.printf("- Tsl2561Util::milliLux(Full = %lu, IR = %lu)\n", (unsigned long)full, (unsigned long)ir);
                                        #endif
                                    }
                            }
                        else
                            {
                                #if defined(DEBUG_STARTUP_TSL2561)
                                    Serial.println(F("- Normalizing Luminosity was NOT successful, Input Values were:"));
                                    Serial.printf("- Utilitiy: Normalized Luminosity(gain = %u, exposure = %u, ScFull = %u, ScIR = %u, Full = %lu, IR = %lu)\n",
                                    gain, exposure, scaledFull, scaledIr, (unsigned long)full, (unsigned long)ir);
                                #endif
                            }
                    }
                else
                    {
                        #if defined(DEBUG_STARTUP_TSL2561)
                            Serial.println(F("- Auto Gain was NOT successful, Input Values were:"));
                            Serial.printf("- Tsl2561Util::autoGain(gain=%u, exposure=%u, ScFull=%u, ScIR=%u)\n", gain, exposure, scaledFull, scaledIr);
                        #endif
                    }

                #if defined(DEBUG)
                    Serial.print(F("- Gain setting is: "));
                    Serial.println(gain);
                    Serial.print(F("- Exposure setting is: "));
                    Serial.println(exposure);
                    Serial.println(F("- Setting up the Light Sensor completed...\n"));
                #endif

                LuxSensor.off();

            }
    #endif

    #if defined(USINGGPS)
        /****************************************************************************************************************************
        * Initialize the GPS Module (Beitian BN-280 GPS) on Serial 7
        ****************************************************************************************************************************/
        #if defined(DEBUG)
            Serial.println(F("\nStarting up the attached GPS Module..."));
        #endif

        restartGPS_GNSS(false, true);  // This will do a cold start of the GPS Module.

        #if defined(DEBUG)
            Serial.println(F("Finished starting up the attached GPS Module...\n"));
        #endif

    #endif

    #if defined(INA226_INSTALLED)
        /*******************************************************************************************************************
        *                            Setup the INA226 Voltge, Current, and Power Sensor.
        * This sensor is located on the Wire1 bus address 0x40 (decimal 64), pins 16 and 17 of the Teensy4.1.
        *******************************************************************************************************************/
        if (!WIVSensor.begin() )
            {
                #if defined(DEBUG_STARTUP_INA226)
                    Serial.println("ERROR - INA226 sensor did not respond,could not connect...");
                #endif
                INA226Present = false;
            }
        else
            {
                #if defined(DEBUG_STARTUP_INA226)
                    Serial.println("INA226 sensor is alive, now setting it up...\n");
                    Serial.println("Setting the calibration numbers up for the INA226 sensor...");
                #endif
                
                
                temp = WIVSensor.setMaxCurrentShunt(8.0f, 0.010f);
                if ( temp != 0)
                    {
                        #if defined(DEBUG_STARTUP_INA226)
                            Serial.println("INA226 sensor Calibration did not return 0, the calibration register is not set...");
                            Serial.printf("This is the number returned: %x\n", temp);
                        #endif
                        
                    }
                else
                    {
                        #if defined(DEBUG_STARTUP_INA226)
                            Serial.println("INA226 sensor - setting Max Current Shunt was successful...\n");
                        #endif
                        
                    }

                if (!WIVSensor.setAverage(1))
                    {
                        #if defined(DEBUG_STARTUP_INA226)
                            Serial.println("ERROR - INA226 sensor setAverage returned false...");
                        #endif
                        
                    }
                else
                    {
                        #if defined(DEBUG_STARTUP_INA226)
                            Serial.println("INA226 sensor - setting number of Averages was successful...\n");
                        #endif
                        
                    }

                if (!WIVSensor.setBusVoltageConversionTime(3))
                    {
                        #if defined(DEBUG_STARTUP_INA226)
                            Serial.println("ERROR - INA226 sensor setBusVoltageConversionTime returned false...");
                        #endif
                        
                    }
                else
                    {
                        #if defined(DEBUG_STARTUP_INA226)
                            Serial.println("INA226 sensor - setting Bus Voltge Conversion Time was successful...\n");
                        #endif
                        
                    }

                if (!WIVSensor.setShuntVoltageConversionTime(3))
                    {
                        #if defined(DEBUG_STARTUP_INA226)
                            Serial.println("ERROR - INA226 sensor setShuntVoltageConversionTime returned false...");
                        #endif
                        
                    }
                else
                    {
                        #if defined(DEBUG_STARTUP_INA226)
                            Serial.println("INA226 sensor - setting Shunt Voltage Conversion Time was successful...\n");
                        #endif
                        
                    }
                INA226Present = true;
            }
    #endif
    
    /*******************************************************************************************************************
    *                     Setup the Timer to generate Interrupts at 1 second interval.
    *******************************************************************************************************************/
    //t1.begin(oneSecCallback, 1'000'000); // 1s


    /****************************************************************************************************
    * IntervalTimer is generally recommended for use only in libraries and advanced applications
    * which require highly precise timing.  Up to 4 IntervalTimer objects may be active simultaneuously.
    * The interval is specified in microseconds, which may be an integer or floating point number,
    * for more highly precise timing.
    * elif (F_CPU == 96,000,000) for Teensy 3.2
    * #define F_BUS 48,000,000
    * (Largest number for unsigned int = 4,294,967,295 decimal)
    * MAX_PERIOD = UINT32_MAX / (F_BUS / 1000000.0)
    * The function requires two input variables:
    * 1. The name of the function to be executed.
    * 2. The interval in microseconds.  The largest number allowed is: 89,478,485 or 89 seconds
    *
    * This function returns true if sucessful.
    * False is returned if all hardware resources are busy, or used by other IntervalTimer objects.
    *
    *****************************************************************************************************/
    
    status = oneSecondTimer.begin(oneSecCallback, 1000000);  // One Second ISR to run every second.
    if (status == false)
        {
            #if defined(DEBUG_STARTUP_CODE)
                Serial.println(F("oneSecondTimer initialization failed"));
            #endif
        }

    status = oneHundredMillisecTimer.begin(oneHundredMSCallback, 100000);  // One Hundred Millisecond ISR to run every 100 milliseconds.
    if (status == false)
        {
            #if defined(DEBUG_STARTUP_CODE)
                Serial.println(F("oneHundredMillisecTimer initialization failed"));
            #endif
        }
 
    status = fiveMillisecTimer.begin(fiveMSCallback, 5000);  // Five MS Timer ISR to run every 5 milliseconds.
    if (status == false)
        {
            #if defined(DEBUG_STARTUP_CODE)
                Serial.println(F("oneHundredMillisecTimer initialization failed"));
            #endif
        }

    #if defined(DEBUG)
        Serial.println(F("Setup finished interval timers setup...\n"));
        clearStatusLine();  // Clear any leftovers in the status line.
        tft.printStatusLine(0,myColors[1],myColors[0],"Setup finished interval timers setup...");
        delay(StatuslineDisplayTime);
    #endif

    #if defined(DEBUG)
        Serial.println(F("Setting up the Software Version on the TFT Screen..\n"));
        clearStatusLine();  // Clear any leftovers in the status line.
        tft.printStatusLine(0,myColors[1],myColors[0],"Setting up the Software Version on the TFT Screen...");
        delay(StatuslineDisplayTime);
    #endif

    //tft.setFontScale(0);  // This is the small font on the screen.
    tft.setTextColor(CYAN, BLACK);  // Set the text color to orange with black backround.
    // This puts the Software Version just below the MASTER title at the top of the tft.
    tft.setTextCursor( ( clockPos[0] - ( Xsize * 15 ) ), ( YLINE1 ));  // Size is set for 8 x 16 pixels.
    tft.print("Project Name: + String(PROJECT_NAME)  SWversion: " + String(VERSION));  // Print Project name and version.
    #if defined(DEBUG)
        Serial.println(F("Setup finished putting the software version on the TFT...\n"));
        clearStatusLine();  // Clear any leftovers in the status line.
        tft.printStatusLine(0,myColors[1],myColors[0],"Setup finished putting the software version on the TFT...");
        delay(StatuslineDisplayTime);
    #endif

    #if defined(DEBUG)
        Serial.println(F("Setting up the UTC Status Dot on the TFT...\n"));
        clearStatusLine();  // Clear any leftovers in the status line.
        tft.printStatusLine(0,myColors[1],myColors[0],"Setting up the UTC Status Dot on the TFT...");
        delay(StatuslineDisplayTime);
    #endif
    statusDotColor = DOT_RED;  // Set the color indicator of the status dot to red.
    printUTCStatusDotOnTFT( ( XMIDDLE ), ( YTOP + ( Ysize * 4 ) + (Ysize / 2) ), RED);  // Print RED dot to indicate beginning status of the corrected UTC Time from the GPS.
    #if defined(DEBUG)
        Serial.println(F("Setup finished placing the UTC Status Dot on the TFT...\n"));
        clearStatusLine();  // Clear any leftovers in the status line.
        tft.printStatusLine(0,myColors[1],myColors[0],"Setup finished placing the UTC Status Dot on the TFT...");
        delay(StatuslineDisplayTime);
    #endif

    //MTP.begin();

    #if defined(DEBUG_STARTUP_LITTLEFS_CODE)
        Serial.println(F("Initializing LittleFS in the Onboard QSPI RAM..."));
        Serial.println(F("Creating the character string for the File Name..."));
    #endif

    NumChars = sprintf( FileNameChars,"EdsEnvSysData-%d-%d-%d.csv", currentDate[1], currentDate[0], currentDate[2] );

    #if defined(DEBUG_STARTUP_LITTLEFS_CODE)
        Serial.print(F("Size of the assembled character string for the File Name: "));
        Serial.println(NumChars);
        Serial.print(F("File Name assembled for today: "));
        Serial.println(FileNameChars);
        Serial.println("");
    #endif

    // See if you are able to create a RAM disk in the space alotted.
    // qspiRamDiskBuffer = is the name of the array created, sizeof(qspiRamDiskBuffer) is how large the 
    // array is, in our case 1MB.
    // Returns true if File System is created, formatted with quick format, and mounted.
    if (!qspiRamFileSystem.begin(qspiRamDiskBuffer, qspiRamFileSystem_SIZE) )
        {
            #if defined(DEBUG_STARTUP_LITTLEFS_CODE)
                Serial.printf("Error initialization %s\n", "qspiRamFileSystem");
                Serial.println(F("Cannot use the LittleFS File System, it failed to start up properly..."));
            #endif

            noLittleFS = true;            
        }
    else
        {
            #if defined(DEBUG_STARTUP_LITTLEFS_CODE)
                Serial.println(F("LittleFS has been created, formatted with quick format, and mounted..."));
            #endif

            #if defined(DEBUG_STARTUP_LITTLEFS_CODE)
                Serial.printf("qspiRamFileSystem Name is: %s\n", qspiRamFileSystem.getMediaName() );
            #endif

            #if defined(DEBUG_STARTUP_LITTLEFS_CODE)
                Serial.println(F("LittleFS Has been formatted and Initialized, this is the size of the LittleFS file system created:"));
                Serial.printf("    Bytes Used in QSPI RAM: %llu, Bytes Total: %llu\n\n", qspiRamFileSystem.usedSize(), qspiRamFileSystem.totalSize());
            #endif

            if( qspiRamFileSystem.usedSize() == qspiRamFileSystem.totalSize() )
                {
                    #if defined(DEBUG_STARTUP_LITTLEFS_CODE)
                        Serial.printf("\n\n\tWARNING: DISK FULL >>>>>  Bytes Used: %llu, Bytes Total:%llu\n\n", qspiRamFileSystem.usedSize(), qspiRamFileSystem.totalSize());
                    #endif                  

                    diskFull = true;
                }
            else
                {
                    noLittleFS = false;

                    // Creates a file if not present, FILE_WRITE_BEGIN will create the file.
                    #if defined(DEBUG_STARTUP_LITTLEFS_CODE)
                        Serial.println(F("Creating the File..."));
                    #endif

                    qspiRamDataFile = qspiRamFileSystem.open(FileNameChars, FILE_WRITE_BEGIN);

                    fileLength = qspiRamDataFile.size();

                    #if defined(DEBUG_STARTUP_LITTLEFS_CODE)
                        Serial.printf("%s started with %llu bytes\n", FileNameChars, fileLength );
                        Serial.println(F("Now checking if the Data File qspiRamDataFile exists...\n"));
                    #endif

                    if (qspiRamDataFile)
                        {
                            qspiRamDataFilePresent = true;
                            #if defined(DEBUG_STARTUP_LITTLEFS_CODE)
                                Serial.printf("File %s exists and is ready for writing...\n", FileNameChars );
                            #endif

                            write_data = true;

                            #if defined(DEBUG_STARTUP_LITTLEFS_CODE)
                                Serial.println(F("Now creating the CSV header line at the top of the File..."));
                            #endif

                    
                            NumChars = sprintf(dataFileLine,"  Time  ,BME680TempC,BME680TempF,BME680BarPres,BME680RHumdity,BME680GasSensor,BME680Altitude,MCP9808TempC,MCP9808TempF,TMP117TempC,TMP117TempF,FullSpectrumLuminosity,IRLuminosity,OutputInLux,\r");

                            #if defined(DEBUG_STARTUP_LITTLEFS_CODE)
                                Serial.print(F("Size of the assembled character array for the 1st line of the File: "));
                                Serial.println(NumChars);
                                Serial.println(F("This is the Line of characters to put into the File:"));
                                Serial.println(dataFileLine);
                            #endif

                            qspiRamDataFile.write(dataFileLine);  // Now write data to file.

                            #if defined(DEBUG_STARTUP_LITTLEFS_CODE)
                                Serial.println(F("Printed the header line to the File..."));
                            #endif
                                            
                            record_count++;

                            #if defined(DEBUG_STARTUP_LITTLEFS_CODE)
                                Serial.print("The Data File record count is now: ");
                                Serial.print(record_count);
                                Serial.println(" Records");
                            #endif

                            qspiRamDataFile.flush();  // Write data to file.

                            #if defined(DEBUG_STARTUP_LITTLEFS_CODE)
                                Serial.printf("The file is now this size (In bytes) Total: %llu\n", qspiRamDataFile.size());
                                Serial.println("\nLogging Data!!!\n");
                            #endif

                            #if defined(DEBUG_STARTUP_LITTLEFS_CODE)
                                Serial.println(F("Adding the RAMDISK file system to the MTP File System..."));
                            #endif

                            //index_sdio_storage = MTP.addFilesystem(qspiRamFileSystem, RamDiskName);  // This line adds the RAMDISK to MTP and gives it a name.

                            if (index_sdio_storage >= 1)
                                {
                                    #if defined(DEBUG_STARTUP_LITTLEFS_CODE)
                                        Serial.printf("The MTP File System Count is %u...\n\n", index_sdio_storage );
                                    #endif
                                }
                            else
                                {
                                    #if defined(DEBUG_STARTUP_LITTLEFS_CODE)
                                        Serial.println(F("The MTP File System is less than 1, No MTP File System was created...\n\n"));
                                    #endif
                                }       
                        }
                    else
                        {
                            qspiRamDataFilePresent = false;
                            write_data = false;

                            #if defined(DEBUG_STARTUP_LITTLEFS_CODE)
                                Serial.println(F("Error, The Data File qspiRamDataFile does not exist...\n"));
                            #endif

                            #if defined(DEBUG_STARTUP_LITTLEFS_CODE)
                                Serial.println(F("Adding the RAMDISK file system to the MTP File System..."));
                            #endif
                            //index_sdio_storage = MTP.addFilesystem(qspiRamFileSystem, RamDiskName);  // This line adds the RAMDISK to MTP and gives it a name.

                            if (index_sdio_storage >= 1)
                                {
                                    #if defined(DEBUG_STARTUP_LITTLEFS_CODE)
                                        Serial.printf("The MTP File System Count is %u...\n\n", index_sdio_storage );
                                    #endif
                                }
                            else
                                {
                                    #if defined(DEBUG_STARTUP_LITTLEFS_CODE)
                                        Serial.println(F("The MTP File System is less than 1, No MTP File System was created.../n"));
                                    #endif
                                }        
                        }
                }
        }

    #if defined(DEBUG)
        Serial.println(F("Setup finished the LittleFS QSPI RAM File System Setup...\n"));
        clearStatusLine();  // Clear any leftovers in the status line.
        tft.printStatusLine(0, myColors[1], myColors[0], "Setup finished the LittleFS QSPI RAM File Ststem Setup...");
        delay(StatuslineDisplayTime);
    #endif

    #if defined(DEBUG)
        Serial.println(F("Setting up the Sunrise - Sunset information...\n"));
        clearStatusLine(); // Clear any leftovers in the status line.
        tft.printStatusLine(0, myColors[1], myColors[0], "Setting up the Sunrise - Sunset information...");
        delay(StatuslineDisplayTime);
        clearStatusLine(); // Clear any leftovers in the status line.
    #endif

    getSunriseSunset();  // This gets the sunrise and sunset times for today.
    printSunriseSunsetToTFT();  // Print to top middle of the TFT.
    
    #if defined(DEBUG)
        Serial.println(F("Setup finished updating the Sunrise - Sunset information...\n"));
        clearStatusLine(); // Clear any leftovers in the status line.
        tft.printStatusLine(0, myColors[1], myColors[0], "Setup finished updating the Sunrise - Sunset information...");
        delay(StatuslineDisplayTime);
        clearStatusLine(); // Clear any leftovers in the status line.
    #endif

    #if defined(DEBUG)
        Serial.println(F("Setting up the Watch Dog Timer...\n"));
        clearStatusLine(); // Clear any leftovers in the status line.
        tft.printStatusLine(0, myColors[1], myColors[0], "Setting up the Watch Dog Timer...");
        delay(StatuslineDisplayTime);
    #endif

    config.trigger = 18; /* in seconds, 0->128, trigger is how long before the watchdog callback fires */
    config.timeout = 20; /* in seconds, 0->128, timeout is how long before not feeding will the watchdog reset */
    config.callback = WDTCallback;

    wdt.begin(config);

    #if defined(DEBUG)
        Serial.println(F("Setup finished the Watch Dog Timer setup...\n"));
        clearStatusLine(); // Clear any leftovers in the status line.
        tft.printStatusLine(0, myColors[1], myColors[0], "Setup finished the Watch Dog Timer setup...");
        delay(StatuslineDisplayTime);
        clearStatusLine(); // Clear any leftovers in the status line.
    #endif

    clearStatusLine();  // Clear any leftovers in the status line.
    tft.printStatusLine(0,myColors[1],myColors[0],"End of Setup...");
    delay(StatuslineDisplayTime);
    clearStatusLine(); // Clear any leftovers in the status line.

    wdt.feed(); // Kick the dog every 10 seconds, its set to reset the teensy in 20 seconds.

    #if defined(DEBUG)
        Serial.println(F("End of setup...\n"));
    #endif
}  // End of Setup




/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/*  @brief      Arduino method for the main program loop
    @details    This is the main program for the Arduino IDE, it is an infinite loop and keeps on repeating.
    @return   void
*/
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
void loop()
    {
        //bool temp;

        if (TPtouched == false)
            {
                if (preferencesInProgressFlag == false)
                    {
                        if (oneSecFlag == true)
                            {
                                
                                // These events occur every second.
                                /*******************************************************************************************************************
                                * Get current time from DS3231 and put into variables curentTime[0] (hh), [1] (mm), & [2] (ss).
                                *******************************************************************************************************************/
                                if (DS3231Clock.read(tm))
                                    {
                                        lastTimeSetByClock = makeTime(tm);  // Converts tmElements array into a Time_T (UNIX Time), LastTimeSetByClock is a Time_T (UNIX Time) variable.

                                        currentTime[0]      = (tm.Hour);
                                        currentTime[1]      = (tm.Minute);
                                        currentTime[2]      = (tm.Second);
                                        currentDate[0]      = (tm.Day);
                                        currentDate[1]      = (tm.Month);
                                        currentDate[2]      = (tmYearToCalendar(tm.Year));
                                        currentDayOfWeek    = (tm.Wday);  // Put the Day of the Week into the currentDayOfWeek Variable.

                                        breakTime( lastTimeSetByClock, DateTimeFlds );  // This converts the UNIX Time to DateTimeFields format.
                                        DateTimeFlds.wday = (tm.Wday - 1);  // DateTimeFields uses 0 -> 6 for Week days.
                                    }
                                else
                                    {
                                        #if defined(DEBUG_LOOP_TFTSTATUS_LINE_INFO)
                                            clearStatusLine();  // Clear any leftovers in the status line.
                                            tft.printStatusLine(0,myColors[2],myColors[11],"Error - No DS3231 Present, no time to display...");  // Print this in Red.
                                            delay(MainLoopStatuslineDisplayTime);  // About .2 Seconds.
                                        #endif

                                        if (DS3231Clock.chipPresent())
                                            {
                                                Serial.println(F("The DS3231 is stopped.  Please run the SetTime"));
                                                Serial.println(F("example to initialize the time and begin running.\n"));
                                            }
                                        else
                                            {
                                                Serial.println(F("DS3231 read error!  Please check the circuitry.\n"));
                                            }
                                    }

                                if ((currentTime[0] >= timeToDimTheScreen) || (currentTime[0] < TimeToWakeTheScreen))
                                    {  // Night Time Brightness is lower, with red text and a red clock face.
                                        //tft.brightness(nightTimeScreenBrightness);  // Set the TFT brightness to the night time setting.
                                        tft.textColor(RED, BLACK);
                                        tft.setTextColor(RED);  // Set text color, text background color is black.
                                        tft.setBackGroundColor(BLACK);
                                        nightTimeFlag = true;  // It's night time.
                                        if (currentTime[0] == timeToDimTheScreen)
                                            {
                                                colorChangeOccured = true;
                                            }
                                        drawGauge(clockPos, 0, 360, RED, RED, RED);  // This draws the the round clock face with the major & minor tick marks.
                                        switch (statusDotColor)
                                            {
                                                case DOT_RED:
                                                    printUTCStatusDotOnTFT( ( XMIDDLE ), ( YTOP + ( Ysize * 4 ) + (Ysize / 2) ), RED);  // Print the status of the corrected UTC Time from the GPS.
                                                    break;
                                                        
                                                case DOT_YELLOW:
                                                    printUTCStatusDotOnTFT( ( XMIDDLE ), ( YTOP + ( Ysize * 4 ) + (Ysize / 2) ), YELLOW);  // Print the status of the corrected UTC Time from the GPS.
                                                    break;
                                                        
                                                case DOT_GREEN:
                                                    printUTCStatusDotOnTFT( ( XMIDDLE  ), ( YTOP + ( Ysize * 4 ) + (Ysize / 2) ), GREEN);  // Print the status of the corrected UTC Time from the GPS.
                                                    break;
                                                        
                                                default:
                                                    printUTCStatusDotOnTFT( ( XMIDDLE ), ( YTOP + ( Ysize * 4 ) + (Ysize / 2) ), BLACK);  // Print the status of the corrected UTC Time from the GPS.
                                                    break;
                                            }
                                    }
                                else
                                    {  // Day Time brightness is full power with white text and a white clock face
                                        //tft.brightness(dayTimeScreenBrightness);
                                        tft.textColor( WHITE, BLACK);
                                        tft.setTextColor( WHITE);  // Set text color, text background color is black.
                                        tft.setBackGroundColor(BLACK);
                                        nightTimeFlag = false;  // It's day time.
                                        if (currentTime[0] == TimeToWakeTheScreen )
                                            {
                                                colorChangeOccured = true;
                                            }
                                        drawGauge(clockPos, 0, 360, WHITE, WHITE, WHITE);  // This draws the the round clock face with the major & minor tick marks.
                                        switch (statusDotColor)
                                            {
                                                case DOT_RED:
                                                    printUTCStatusDotOnTFT( ( XMIDDLE ), ( YTOP + ( Ysize * 4 ) + (Ysize / 2) ), RED);  // Print the status of the corrected UTC Time from the GPS.
                                                    break;
                                                        
                                                case DOT_YELLOW:
                                                    printUTCStatusDotOnTFT( ( XMIDDLE ), ( YTOP + ( Ysize * 4 ) + (Ysize / 2) ), YELLOW);  // Print the status of the corrected UTC Time from the GPS.
                                                    break;
                                                        
                                                case DOT_GREEN:
                                                    printUTCStatusDotOnTFT( ( XMIDDLE ), ( YTOP + ( Ysize * 4 ) + (Ysize / 2) ), GREEN);  // Print the status of the corrected UTC Time from the GPS.
                                                    break;
                                                        
                                                default:
                                                    printUTCStatusDotOnTFT( ( XMIDDLE ), ( YTOP + ( Ysize * 4 ) + (Ysize / 2) ), BLACK);  // Print the status of the corrected UTC Time from the GPS.
                                                    break;
                                            }
                                    }

                                if (currentTime[2] == 0 && (currentTime[1] == 0) && (currentTime[0] == 0))  // Seconds = zero, Minutes = 0, and hours = 0.
                                    { 
                                        itsMidnight = true;  // The clock has just struck midnight.

                                        #if defined(DEBUG_LOOP_MIDNIGHT_TIME)
                                            Serial.println(F("\nMain Loop - Now stopping the logging of data and moving the Environmental data file to SD Card..."));
                                        #endif

                                        if( (gpsUBXDataStruct.fixType > 1) && (gpsUBXDataStruct.fixType < 5) )
                                            {
                                                // We have a good fix, so set the sunrise and sunset for our current location.
                                                setLatLonTimeZone();  // This sets the Latitude, Longitude, and hours offset from GMT.
                                            }
                                        else
                                            {
                                                // Set the Latitude and Longitude to the city of London, or GMT
                                                LATITUDE =  51.509865;
                                                LONGITUDE = -0.118092;
                                                DST_OFFSET = 0;
                                            }
                                        
                                        getSunriseSunset();  // This gets the sunrise and sunset times for today.

                                        printSunriseSunsetToTFT();  // Print to top middle of the TFT.

                                        //insideDailyHighTemp = sensorState.Temperature;  // Set inside Daily High Temp to ambient at midnight.
                                        //insideDailyLowTemp = sensorState.Temperature;  // Set inside Daily Low Temp to ambient at midnight.
                    
                                        //outsideDailyHighTemp = WeatherDataStruct.Temperature;  // Set outside Daily High Temp to ambient at midnight.
                                        //outsideDailyLowTemp = WeatherDataStruct.Temperature;  // Set outside Daily Low Temp to ambient at midnight.
                                    }

                                #if defined(USINGGPS)
                                    if ( (currentTime[0] == 2) && (currentTime[2] == 0) && (currentTime[1] == 0) && (GPS_GNSS_Present == true) )  // Hours = two, It is 2AM (02:00).
                                        {
                                            updateGPSFlag = true;  // Setting this flag means that the next 2 second interrupt comes around, it will update the RTC from the GPS.
                                        }
                                #endif

                                drawClockHands(clockPos, currentTime, clockColors);
                                drawPrintTime(( clockPos[0] - (Xsize * 3)) , YLINE6, currentTime[0], currentTime[1], currentTime[2], currentDayOfWeek, currentDate[0], currentDate[1], currentDate[2], false);
                            
                                #if defined(PRINT_TIME_ON_TERMINAL)
                                    printTime(DateTimeFlds); // Print the time to the Terminal.
                                #endif


                                if (INA226Present == true)
                                    {
                                        printINA226VAP();
                                    }

                                

                                // End of one second updates.

                                /*******************************************************************************************************************
                                *                           This section runs every 2 seconds, driven by interrupt.
                                *******************************************************************************************************************/
                                twoSecCount++;
                                if (twoSecCount >= 2)
                                    {
                                        #if defined(USINGGPS)
                                            #if defined(DEBUG_LOOP_TFTSTATUS_LINE_INFO)
                                                clearStatusLine();  // Clear any leftovers in the status line.
                                                tft.printStatusLine(0,myColors[1],myColors[0],"Updating the position from GPS...");
                                                delay(MainLoopStatuslineDisplayTime);  // About .2 Seconds
                                            #endif

                                            if ( (gpsUBXDataStruct.valid == true) && (GPS_GNSS_Present == true))
                                                {
                                                    // Put "GPS Present" on the TFT.
                                                    tftPrintGPSPresentHeader( ( XRIGHT - ( Xsize * 10) ), ( YMIDDLE - (Ysize * 2) ), 1 );

                                                    printGPSPositionOnTFT();
                                                    #if defined(DEBUG_GPS_LOOP_MESSAGES)
                                                        printGPSPositionOnMonitor();
                                                    #endif

                                                    if (preferencesInProgressFlag == false)
                                                        {
                                                            #if defined(USINGGPS)
                                                                if (updateGPSFlag == true)  //This means that it is 2AM in the morning, which is the time to update the internal Clock.
                                                                    {
                                                                        #if defined(DEBUG_LOOP_TFTSTATUS_LINE_INFO)
                                                                            clearStatusLine();  // Clear any leftovers in the status line.
                                                                            tft.printStatusLine(0,myColors[1],myColors[0],"Updating the DS3231 Clock Time from GPS...");
                                                                            delay(MainLoopStatuslineDisplayTime);  // About .2 Seconds
                                                                        #endif

                                                                        if (updateTimeFromGPS())  // This gets the GMT Time from the GPS attached to Serial port 1.
                                                                            {
                                                                                #if defined(DEBUG_LOOP_TFTSTATUS_LINE_INFO)
                                                                                    clearStatusLine();  // Clear any leftovers in the status line.
                                                                                    tft.printStatusLine(0,myColors[1],myColors[0],"Updating the time from GPS Failed...");
                                                                                    delay(MainLoopStatuslineDisplayTime);  // About .2 Seconds.
                                                                                #endif

                                                                                #if defined(DEBUG_GPS_LOOP_MESSAGES)
                                                                                    Serial.println(F("Error: Did not update DS3231 Clock with GPS time!"));
                                                                                    Serial.print(F("statusDotColor is: "));
                                                                                    Serial.println(statusDotColor);
                                                                                    Serial.print(F("UTCTimeCorrected flag: "));
                                                                                    Serial.println(UTCTimeCorrected);
                                                                                #endif
                                                                            }
                                                                        else
                                                                            {
                                                                                #if defined(DEBUG_GPS_LOOP_MESSAGES)
                                                                                    Serial.println(F("Updated DS3231 Clock with GPS time!"));
                                                                                    Serial.print(F("statusDotColor is: "));
                                                                                    Serial.println(statusDotColor);
                                                                                    Serial.print(F("UTCTimeCorrected flag: "));
                                                                                    Serial.println(UTCTimeCorrected);
                                                                                #endif
                                                                            }

                                                                        #if defined(DEBUG_GPS_LOOP_MESSAGES)
                                                                            printGPSPositionOnMonitor();
                                                                        #endif
                                                                        updateGPSFlag = false;
                                                                    }

                                                            #endif
                                                        }
                                                    gpsUBXDataStruct.valid = false;  // Data from GPS has been consumed, so no longer valid.
                                                }
                                            else
                                                {
                                                    // No valid data from GPS, or No GPS is present.

                                                    if (GPS_GNSS_Present == true)
                                                        {
                                                            #if defined(DEBUG_GPS_LOOP_MESSAGES)
                                                                Serial.println(F("No Valid Data from the GPS Module..."));
                                                            #endif

                                                            GPS_Not_Valid_Counter++;

                                                            // Count the number of tries to get a fix, in order to restart the GPS System every 30 seconds.
                                                            // Put "GPS Present", "No Valid Data", or "Restarting the GPS" on the TFT.
                                                            tftPrintGPSPresentHeader( ( XRIGHT - ( Xsize * 10) ), ( YMIDDLE - (Ysize * 2) ), 1 );
                                                            if (GPS_Not_Valid_Counter == 150)  // 150 two second counts is 5 minutes, in order to restart the GPS System every 5 minutes.
                                                                {
                                                                    tftPrintRestartGPS( ( XRIGHT - ( Xsize * 12 ) ), ( YMIDDLE ) );  // Display the Restarting the GPS System on the TFT.
                                                                    restartGPS_GNSS(true, false);  // Do a warm restart of the GPS/GNSS module connected on the Serial Port.
                                                                    GPS_Not_Valid_Counter = 0;
                                                                }
                                                            else
                                                                {
                                                                    // Put "No Valid Data" on the TFT.
                                                                    tftPrintGPSNoValidData( ( XRIGHT - ( Xsize * 12 ) ), ( YMIDDLE - Ysize ) );  // Display the No Valid Data on the TFT.
                                                                }  
                                                        }
                                                    else
                                                        {
                                                            #if defined(DEBUG_GPS_LOOP_MESSAGES)
                                                                Serial.println(F("No GPS Module is present..."));
                                                            #endif
                                                            // Print "No GPS" to the TFT and blank all GPS Data.
                                                            tftPrintGPSPresentHeader( ( XRIGHT - ( Xsize * 10) ), ( YMIDDLE - (Ysize * 2) ), 0 );
                                                            clearTFTSensorData( ( XRIGHT - ( Xsize * 12 ) ), ( YMIDDLE - Ysize ), XRIGHT - ( XRIGHT - ( Xsize * 12 ) ), ( YMIDDLE + (fontYsize * 6) ) );
                                                        }
                                                }  // End of if ( (gpsUBXDataStruct.valid == true) && (GPS_GNSS_Present == true)).

                                        #endif
                        
                                        twoSecCount = 0;
                                    }  // End of two second updates.

                                // Begin the ten second updates.                        
                                tenSecCount++;
                                if (tenSecCount >= 10)
                                    {
                                        #if defined(DEBUG46)  // This is the WatchDog debug flag.
                                            wdt.feed();  // Kick the dog every 10 seconds, its set to reset the teensy in 12 seconds.
                                            Serial.println("Reset the WatchDog Timer");
                                        #else
                                            wdt.feed();  // Kick the dog every 10 seconds, its set to reset the teensy in 12 seconds.
                                        #endif

                                        #if defined(TMP117_INSTALLED)
                                            if (noTMP117 == false)
                                                {
                                                    if (SensorStruct.tmp117DataValid == false)
                                                        {
                                                            #if defined(DEBUG_LOOP_TFTSTATUS_LINE_INFO)
                                                                clearStatusLine();  // Clear any leftovers in the status line.
                                                                tft.printStatusLine(0,myColors[1],myColors[0],"Processing the data from TMP117...");
                                                            #endif
                                                            tmp117TempSen.update();  // This class call checks for any update on the temperature from the TMP117 Temp Sensor, if it finds one it executes the callback routine.
                                                        }
                                                    else
                                                        {
                                                            displayTMP117Temp(XLEFT, YTOP, true, BME680Sensor.get_offset_temp());
                                                        }
                                                    
                                                }
                                        #endif
                        
                                        #if defined(BME680_INSTALLED)
                                            if (noBME680 == false)
                                                {
                                                    if (SensorStruct.BME680DataValid == false)
                                                        {
                                                            #if defined(DEBUG_LOOP_TFTSTATUS_LINE_INFO)
                                                                clearStatusLine();  // Clear any leftovers in the status line.
                                                                tft.printStatusLine(0,myColors[1],myColors[0],"Processing the data from BME680...");
                                                            #endif

                                                            #if defined(DEBUG_LOOP_BME680_OUTPUT)
                                                                Serial.println("BME680 Data Valid is false, getting new Sensor Data...\n");
                                                            #endif
                                                            getBME680SensorData();  // Sets valid flag if data is valid.
                                                        }
                                                    else
                                                        {
                                                            #if defined(DEBUG_LOOP_BME680_OUTPUT)
                                                                Serial.println("Getting new Sensor Data...\n");
                                                            #endif
                                                            getBME680SensorData();  // Get new sensor data.
                                                            drawPrintInsideTempPresHum(XRIGHT - (Xsize * 16), YTOP, SensorStruct.BME680TemperatureF, 
                                                            SensorStruct.BME680Baro_Pressure, SensorStruct.BME680Relative_Humidity, SensorStruct.BME680gasSensor, SensorStruct.BME680altitude);

                                                            //drawPrintInsideHighLowTempsTFT( ( XRIGHT - (Xsize * 31) ),  ( YTOP + (Ysize * 9) ) );  // Print the days high and low on the TFT
                                                        }
                                                }

                                                /*
                                                if( continueLogggingDataToRamDisk() )  // Returns false is there is a problem.
                                                    {
                                                        #if defined(DEBUG_LOOP_TEN_SECOND_COUNT)
                                                            Serial.printf("\nLogged sensor data to LittleFS file, Total Number of Records in File: %d...\n", record_count);
                                                        #endif

                                                        #if defined(DEBUG_LOOP_TFTSTATUS_LINE_INFO)
                                                            clearStatusLine();  // Clear any leftovers in the status line.
                                                            tft.printStatusLine(0,myColors[1],myColors[0],"Logged sensor data to LittleFS file...");
                                                        #endif
                                                    }
                                                else
                                                    {
                                                        #if defined(DEBUG_LOOP_TEN_SECOND_COUNT)
                                                            Serial.println("Error, Sensor data not logged to LittleFS file...");
                                                        #endif

                                                        #if defined(DEBUG_LOOP_TFTSTATUS_LINE_INFO)
                                                            clearStatusLine();  // Clear any leftovers in the status line.
                                                            tft.printStatusLine(0,myColors[2],myColors[0],"Error, Sensor data not logged to LittleFS file...");
                                                        #endif
                                                    }
                                                */
                                        #endif

                                        #if defined(DEBUG_LOOP_TFTSTATUS_LINE_INFO)
                                            clearStatusLine();  // Clear any leftovers in the status line.
                                        #endif
                                        
                                        tenSecCount = 0;
                                    }  // End of ten second updates.

                                // Begin thirty second updates.
                                thirtySecCount++;
                                if (thirtySecCount >= 30)
                                    {
                                        #if defined(USINGGPS)
                                            if ( (UTCTimeCorrected == false) && (gpsUBXDataStruct.validTime == 1) && (gpsUBXDataStruct.validDate == 1) && (gpsUBXDataStruct.fullyResolved == 1) )
                                                {
                                                    #if defined(DEBUG_LOOP_TFTSTATUS_LINE_INFO)   
                                                        clearStatusLine();  // Clear any leftovers in the status line.
                                                        tft.printStatusLine(0,myColors[1],myColors[0],"Updating the time from GPS...");
                                                        delay(MainLoopStatuslineDisplayTime);  // About .2 Seconds.
                                                    #endif

                                                    #if defined(DEBUG_GPS_LOOP_MESSAGES)
                                                        Serial.print(F("The Clock has not been corrected yet, Correcting..."));

                                                        Serial.print(F("UTCTimeCorrected Flag: "));
                                                        Serial.println(UTCTimeCorrected);

                                                        Serial.print(F("gpsUBXDataStruct.validTime: "));
                                                        Serial.println(gpsUBXDataStruct.validTime, BIN);

                                                        Serial.print(F("gpsUBXDataStruct.validDate: "));
                                                        Serial.println(gpsUBXDataStruct.validDate, BIN);

                                                        Serial.print(F("gpsUBXDataStruct.fullyResolved: "));
                                                        Serial.println(gpsUBXDataStruct.fullyResolved);

                                                    #endif

                                                    if (updateTimeFromGPS())  // This gets the GMT Time from the GPS attached to Serial port 1.
                                                        {
                                                            #if defined(DEBUG_LOOP_TFTSTATUS_LINE_INFO)
                                                                clearStatusLine();  // Clear any leftovers in the status line.
                                                                tft.printStatusLine(0,myColors[1],myColors[0],"Updating the time from GPS Failed...");
                                                                delay(MainLoopStatuslineDisplayTime);  // About .2 Seconds.
                                                            #endif

                                                            #if defined(DEBUG_GPS_LOOP_MESSAGES)
                                                                Serial.println(F("Error: Did not update DS3231 Clock with GPS time!"));
                                                                Serial.print(F("statusDotColor is: "));
                                                                Serial.println(statusDotColor);
                                                                Serial.print(F("UTCTimeCorrected flag: "));
                                                                Serial.println(UTCTimeCorrected);
                                                            #endif
                                                        }
                                                    else
                                                        {
                                                            #if defined(DEBUG_GPS_LOOP_MESSAGES)
                                                                Serial.println(F("Updated DS3231 Clock with GPS time!"));
                                                                Serial.print(F("statusDotColor is: "));
                                                                Serial.println(statusDotColor);
                                                                Serial.print(F("UTCTimeCorrected flag: "));
                                                                Serial.println(UTCTimeCorrected);
                                                            #endif
                                                        }
                                                    
                                                }
                                            else
                                                {
                                                    #if defined(DEBUG_GPS_LOOP_MESSAGES)
                                                        Serial.print(F("UTCTimeCorrected flag: "));
                                                        Serial.println(UTCTimeCorrected);

                                                        Serial.print(F("gpsUBXDataStruct.validTime: "));
                                                        Serial.println(gpsUBXDataStruct.validTime, BIN);

                                                        Serial.print(F("gpsUBXDataStruct.validDate: "));
                                                        Serial.println(gpsUBXDataStruct.validDate, BIN);

                                                        Serial.print(F("gpsUBXDataStruct.fullyResolved: "));
                                                        Serial.println(gpsUBXDataStruct.fullyResolved);
                                                    #endif
                                                }
                                        #endif

                                        #if defined(TSL2561_INSTALLED)
                                            if (takeLuxSensorReading() == true)
                                                {
                                                    printLuxReadingsOnTFT();
                                                }
                                            else
                                                {
                                                    #if defined(DEBUG_LOOP_TSL2561)
                                                        Serial.print(F("Lux Sensor readings failed..."));
                                                    #endif
                                                }

                                        #endif

                                        thirtySecCount = 0;
                                    }

                                // Begin with two minute updates.
                                twoMinuteCount++;
                                if (twoMinuteCount >= (60 * 2))  // This happens every 2 minutes.
                                    {
                                        if (GPS_GNSS_Present == false)
                                            {
                                                tftPrintGPSPresentHeader((XRIGHT - (Xsize * 10)), (YMIDDLE - (Ysize * 2)), 2);  // Display Restarting GPS
                                                wdt.feed();  // Kick the dog, its set to reset the teensy in 20 seconds.
                                                restartGPS_GNSS(false, false); // Try to start up the GPS if it failed upon startup.
                                            }

                                        twoMinuteCount = 0;
                                    }  // End of two minute events.


                                // Begin twelve hour count updates.
                                twelveHourCount++;
                                if (twelveHourCount >= (60 * 60 * 12))  // This happens every twelve hours.
                                    {
                                        twelveHourCount = 0;
                                    }  // End of twelve hour events.

                                oneSecFlag = false;
                            }  // End of one second events.
                    }
                
                
            }
        else  // Touched is true, We have touched the touch panel.
            {
                TPtouched = false;  // Reset the TFT Capacitive touch panel "TPtouched" flag.
                preferencesInProgressFlag = true;  // Set the preferences in progress flag.

                if((touchPanel.newData == true) && (touchPanel.newTouch == true))  // The additional conditional keeps execution time a lot lower (because the .update() method uses a lot of I2C and computation time)
                    {
                        touchPanel.update();
                        /*
                        typedef struct touchRecord
                            {
                                uint8_t numTouches;
                                int16_t t1x;
                                int16_t t1y;
                                int16_t t2x;
                                int16_t t2y;
                                int16_t t3x;
                                int16_t t3y;
                                int16_t t4x;
                                int16_t t4y;
                                int16_t t5x;
                                int16_t t5y;
                                FT5xx6_Gestures_TypeDef gesture;
                                uint32_t timestamp;
                            }FT5xx6_TouchRecord_TypeDef;
                        */
                        touchData = touchPanel.read();  // This class call fills the touchRecord Struct with the data of the touch.
                        touchPanel.clearBuffer();

                        #if defined(LOOP_DEBUG_TOUCH_PANEL)
                            printTouchRecord(touchData);  // Prints the Touch info to the Serial Monitor.
                        #endif
                    }

                delay(300);  // Wait for finger to be removed.

                config.trigger = 55; /* in seconds, 0->128, trigger is how long before the watchdog callback fires */
                config.timeout = 60; /* in seconds, 0->128, timeout is how long before not feeding will the watchdog reset */
                config.callback = WDTCallback;

                wdt.begin(config);  // Change Watch dog timer to 60 seconds for Preferences.

                setPreferences();

                tft.fillScreen(BLACK);  // Clear the tft screen.

                tft.setTextColor(CYAN, BLACK);  // Set the text color to orange with black backround.
                // This puts the Software Version just below the MASTER title at the top of the tft.
                tft.setTextCursor( ( clockPos[0] - ( Xsize * 6 ) ), ( YLINE2 ));  // Size is set for 8 x 16 pixels.
                tft.print("SWversion: " + String(VERSION));  // Print Project version.
                tft.setTextColor(WHITE, BLACK);  // Set the text color to white with black backround.

                printSunriseSunsetToTFT();  // Print to top middle of the TFT.

                drawPrintDayOfWeekToTFT( (clockPos[0] - (Xsize * 3) ) , YLINE6, currentDayOfWeek);

                config.trigger = 18; /* in seconds, 0->128, trigger is how long before the watchdog callback fires */
                config.timeout = 20; /* in seconds, 0->128, timeout is how long before not feeding will the watchdog reset */
                config.callback = WDTCallback;
                wdt.begin(config);  // Change Watch dog timer to 20 seconds back to normal.

                preferencesInProgressFlag = false;  // Reset the preferences in progress flag to false.
                TPtouched = false;  // Reset the TFT Capacitive touch panel "TPtouched" flag.
            }

        
        if (fiveMSFlag == true)  // This flag is set by a 5 millisecond interrupt in hardware.
            {
                int color;
                #if defined(IR_SENSOR_INSTALLED)
                    getTemperatures();  // This gets the temperatures from the IR Sensor.
                    //printValues();
                    for(int i = 0; i < 60; i++)
                        {
                            for(int j = 0; j < 80; j++)
                                {
                                    //color = tft.Color565((rawValues[(i*80) + j]-0)/4, 0, 0);
                                    //tft.drawPixel(i, -j, color);
                                    tft.fillRect(2*i, 2*(80-j), 2, 2, color);
                                }
                        } 
                    
                #endif

                myGNSS.checkUblox(); // Check for the arrival of new data and process it.

                fiveMSFlag = false;
            }
        
        if (oneHundredMSFlag == true)
            {
                //MTP.loop();  // This is mandatory to be placed in the loop code.

                myGNSS.checkCallbacks(); // Check if any callbacks are waiting to be processed.

                oneHundredMSFlag = false;
            }

         #if defined(USINGGPSINTERRUPT)
            if (gpsInterruptOccurred == true)
                {
                    gpsInterruptOccurred = false;
                    Serial.print(".");
                }
        #endif

    }

