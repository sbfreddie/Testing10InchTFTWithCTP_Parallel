//
// File			Buttons_.h
// Library header
//
// Details		<#details#>
//	
// Project	 	Mister Controller
// Developed with [embedXcode](http://embedXcode.weebly.com)
// 
// Author		freddie
// 				Kingston Co.
//
// Date			8/11/18 4:12 PM
// Version		<#version#>
// 
// Copyright	© freddie, 2018
// Licence     <#license#>
//
// See			ReadMe.txt for references
//


// Core library for code-sense - IDE-based

#include "Arduino.h"

#ifndef Buttons
#define Buttons


#include <SPI.h>        // For all SPI transactions on TFT, SD Card, and Touch Screen.
#include "RA8876_t3.h"
#include <Stream.h>     // Needed for serial streaming stuff.
/*    Base class, abstract     */

extern RA8876_t3 tft;

/*******************************************************************************************************************
* These definitions are for debugging the Buttons.cpp file to find problems.
*******************************************************************************************************************/
//#define DEBUG_CIRCLE                    // This is for showing the details of the circle object.
//#define DEBUG_ELLIPSE                   // This is for showing the details of the ellipse object.
//#define DEBUG_RECTANGLE                 // This is for showing the details of the rectangle object.
//#define DEBUG_RNDRECTANGLE              // This is for showing the details of the round rectangle object.
//#define DEBUG_RNDRECTANGLE_DRAW         // This is for showing the details of the round rectangle draw Code.
//#define DEBUG_TRIANGLE                  // This is for showing the details of the triangle object.
//#define DEBUG_SELECTABLE_SHAPE_BUTTON   // This is for showing the details of the selectable shape button object.
#define CLASS_BUTTON_DEBUG_SHAPE        // This is for showing the details of the Shape Class.

// Touch screen struct.
typedef struct Point
{
    
    int16_t xPosition;
    int16_t yPosition;
    
} TouchScreenPoints_t;

typedef struct Points
{
    
    int16_t width;
    int16_t height;
    
} WidthsAndHeights_t;

typedef struct EllPoints
{
    
    int16_t longAxisLength;
    int16_t shortAxisLength;
    
} LongAndShortAxis_t;


enum Figure_types
{
    TRIANGLE,
    RECTANGLE,
    CIRCLE,
    ELLIPSE,
    RNDRECTANGLE
};

enum On_Figure
{
    ON_TRIANGLE,
    ON_RECT,
    ON_CIRCLE,
    ON_ELLIPSE,
    ON_RNDRECT,
    ERROR
};

/************** I added a few colors (Ed 6/2/2024) **********************/
//https://i.pinimg.com/736x/4b/50/12/4b5012fc9d868d0394da7fa8217d7f92.jpg
#define BLACK		0x0000
#define GRAYSCALE 	0x0841
#define WHITE		0xffff
#define RED			0xf800
#define LIGHTRED	0xfc10
#define CRIMSON		0x8000
#define LIGHTORANGE 0xFC80
#define DARKORANGE  0xFB60
#define PINK        0xFCFF
#define YELLOW		0xffe0
#define LIGHTYELLOW	0xfff0
#define DARKYELLOW	0x8400 // mustard
#define GREEN		0x07e0
#define PALEGREEN	0x87f0
#define DARKGREEN	0x0400
#define BLUE		0x001f
#define LIGHTBLUE	0x051f
#define SKYBLUE		0x841f
#define DARKBLUE	0x0010
#define CYAN		0x07ff
#define LIGHTCYAN	0x87ff
#define DARKCYAN	0x0410
#define MAGENTA		0xf81f
#define VIOLET		0xfc1f
#define BLUEVIOLET	0x8010
#define PURPLE      0x8017
#define ORCHID		0xA145
#define LIGHTGREY 	0xB5B2 



/*
enum Colors
{
    tftBLACK        = BLACK,
    tftWHITE        = WHITE,
    tftRED          = RED,
    tftLIGHTRED     = LIGHTRED,
    tftGREEN        = GREEN,
    tftPALEGREEN    = PALEGREEN,
    tftDARKGREEN    = DARKGREEN,
    tftBLUE         = BLUE,
    tftLIGHTBLUE    = LIGHTBLUE,
    tftSKYBLUE      = SKYBLUE,
    tftDARKBLUE     = DARKBLUE,
    tftYELLOW       = YELLOW,
    tftLIGHTYELLOW  = LIGHTYELLOW,
    tftDARKYELLOW   = DARKYELLOW,  // mustard
    tftCYAN         = CYAN,
    tftLIGHTCYAN    = LIGHTCYAN,
    tftDARKCYAN     = DARKCYAN,    
    tftMAGENTA      = MAGENTA,
    tftVIOLET       = VIOLET,
    tftBLUEVIOLET   = BLUEVIOLET,
    tftORCHID       = ORCHID
};
*/


uint16_t getRandomColor();

/*******************************************************************************************************************
* These definitions are for the RA8876 TFT display.
*******************************************************************************************************************/

/*******************************************************************************************************************
* These variables are for the horizontal pixel size (BUTTONXsize), Vertical pixel size (BUTTONYsize), LineNumber (0-271), (0-479)
* or (0-599), and current position of the cursor (Xposition) (0-1023) or (0-799).
* The FONTSCALE varible is for the multiplier of the standard (8 x 16) font size provided with the TFT lib.
* A multiplier of 0 means the font size will be 8 x 16, a multiplier of 1 means the font size will be 16 x 32 ...
*******************************************************************************************************************/

/// Uncomment one of these display definition:
//#define ButtonTFTM043
//#define ButtonTFTM07_5
//#define ButtonTFTM08
//#define ButtonTFTM09
#define ButtonTFTM07_6
//#define ButtonTFTM101


#if defined(ButtonTFTM043)
    #define BUTTONX_CONST 480  // These setting are for the 4.2" display (ER-TFTM043-3) 480 x 272 pixels.
    #define BUTTONY_CONST 272  // These setting are for the 4.2" display (ER-TFTM043-3) 480 x 272 pixels.
    #define BUTTOM_FONT_SCALE 1

    #if (BUTTON_FONT_SCALE  == 0)
        #define BUTTONXsize 8
        #define BUTTONYsize 16

    #elif (BUTTON_FONT_SCALE  == 1)
        #define BUTTONXsize 16
        #define BUTTONYsize 32

    #elif (BUTTON_FONT_SCALE  == 2)
        #define BUTTONXsize 32
        #define BUTTONYsize 64

    #elif (BUTTON_FONT_SCALE  == 3)
        #define BUTTONXsize 64
        #define BUTTONYsize 128
    #endif  // #if BUTTON_FONT_SCALE  == 0

    #define BUTTONYnumberOfRows (BUTTONY_CONST / BUTTONYsize)
    #define BUTTONXnumberOfColumns (BUTTONX_CONST / BUTTONXsize)
#endif


/*******************************************************************************************************************
* These definitions are for the TFTM07, TFTM08, or TFTM09 in (X = 800, Y = 480) mode which has 50 Columns,
* and 15 rows of text when the display is in the Landscape mode.
*******************************************************************************************************************/

#ifdef ButtonTFTM07_5
    #define BUTTONX_CONST 800  // These setting are for the 7" display (ER-TFTM07-5) 800 x 480 pixels.
    #define BUTTONY_CONST 480  // These setting are for the 7" display (ER-TFTM07-5) 800 x 480 pixels.
    #define BUTTOM_FONT_SCALE 1

    #if (BUTTON_FONT_SCALE  == 0)
        #define BUTTONXsize 8
        #define BUTTONYsize 16

    #elif (BUTTON_FONT_SCALE  == 1)
        #define BUTTONXsize 16
        #define BUTTONYsize 32

    #elif (BUTTON_FONT_SCALE  == 2)
        #define BUTTONXsize 32
        #define BUTTONYsize 64

    #elif (BUTTON_FONT_SCALE  == 3)
        #define BUTTONXsize 64
        #define BUTTONYsize 128
    #endif  // #if BUTTON_FONT_SCALE  == 0

    #define BUTTONYnumberOfRows (BUTTONY_CONST / BUTTONYsize)
    #define BUTTONXnumberOfColumns (BUTTONX_CONST / BUTTONXsize)
#endif


#if defined(ButtonTFTM08)
    #define BUTTONX_CONST 800  // These setting are for the 7" display (ER-TFTM08-5) 800 x 480 pixels.
    #define BUTTONY_CONST 480  // These setting are for the 7" display (ER-TFTM08-5) 800 x 480 pixels.
    #define BUTTOM_FONT_SCALE 1

    #if (BUTTON_FONT_SCALE  == 0)
        #define BUTTONXsize 8
        #define BUTTONYsize 16

    #elif (BUTTON_FONT_SCALE  == 1)
        #define BUTTONXsize 16
        #define BUTTONYsize 32

    #elif (BUTTON_FONT_SCALE  == 2)
        #define BUTTONXsize 32
        #define BUTTONYsize 64

    #elif (BUTTON_FONT_SCALE  == 3)
        #define BUTTONXsize 64
        #define BUTTONYsize 128
    #endif  // #if BUTTON_FONT_SCALE  == 0

    #define BUTTONYnumberOfRows (BUTTONY_CONST / BUTTONYsize)
    #define BUTTONXnumberOfColumns (BUTTONX_CONST / BUTTONXsize)
#endif


#if defined(ButtonTFTM09)
    #define BUTTONX_CONST 800  // These setting are for the 7" display (ER-TFTM09-5) 800 x 480 pixels.
    #define BUTTONY_CONST 480  // These setting are for the 7" display (ER-TFTM09-5) 800 x 480 pixels.
    #define BUTTOM_FONT_SCALE 1

    #if (BUTTON_FONT_SCALE  == 0)
        #define BUTTONXsize 8
        #define BUTTONYsize 16

    #elif (BUTTON_FONT_SCALE  == 1)
        #define BUTTONXsize 16
        #define BUTTONYsize 32

    #elif (BUTTON_FONT_SCALE  == 2)
        #define BUTTONXsize 32
        #define BUTTONYsize 64

    #elif (BUTTON_FONT_SCALE  == 3)
        #define BUTTONXsize 64
        #define BUTTONYsize 128
        #endif  // #if BUTTON_FONT_SCALE  == 0

    #define BUTTONYnumberOfRows (BUTTONY_CONST / BUTTONYsize)
    #define BUTTONXnumberOfColumns (BUTTONX_CONST / BUTTONXsize)
#endif


#if defined(ButtonTFTM07_6)
    #define BUTTONX_CONST 1024  // These setting are for the 7" display (ER-TFTM07-6) 1024 x 600 pixels.
    #define BUTTONY_CONST 600  // These setting are for the 7" display (ER-TFTM07-6) 1024 x 600 pixels.
    #define BUTTOM_FONT_SCALE 1

    #if (BUTTON_FONT_SCALE  == 0)
        #define BUTTONXsize 8
        #define BUTTONYsize 16

    #elif (BUTTON_FONT_SCALE  == 1)
        #define BUTTONXsize 16
        #define BUTTONYsize 32

    #elif (BUTTON_FONT_SCALE  == 2)
        #define BUTTONXsize 32
        #define BUTTONYsize 64

    #elif (BUTTON_FONT_SCALE  == 3)
        #define BUTTONXsize 64
        #define BUTTONYsize 128
    #endif  // #if BUTTON_FONT_SCALE  == 0

    #define BUTTONYnumberOfRows (BUTTONY_CONST / BUTTONYsize)
    #define BUTTONXnumberOfColumns (BUTTONX_CONST / BUTTONXsize)
#endif


#if defined(ButtonTFTM101)
    #define BUTTONX_CONST 1024  // These setting are for the 10.1" display (ER-TFTM101-5) 1024 x 600 pixels.
    #define BUTTONY_CONST 600  // These setting are for the 10.1" display (ER-TFTM101-5) 1024 x 600 pixels.
    #define BUTTOM_FONT_SCALE 1

    #if (BUTTON_FONT_SCALE  == 0)
        #define BUTTONXsize 8
        #define BUTTONYsize 16

    #elif (BUTTON_FONT_SCALE  == 1)
        #define BUTTONXsize 16
        #define BUTTONYsize 32

    #elif (BUTTON_FONT_SCALE  == 2)
        #define BUTTONXsize 32
        #define BUTTONYsize 64

    #elif (BUTTON_FONT_SCALE  == 3)
        #define BUTTONXsize 64
        #define BUTTONYsize 128
    #endif  // #if BUTTON_FONT_SCALE  == 0

    #define BUTTONYnumberOfRows (BUTTONY_CONST / BUTTONYsize)
    #define BUTTONXnumberOfColumns (BUTTONX_CONST / BUTTONXsize)
#endif


/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/*******************************************************************************************************************
* This Class is the base class for all the Button objects.
*
* Needs:
*   Nothing.
* Returns:
*   Nothing.
*******************************************************************************************************************/
class Shape : public RA8876_t3
{
public:
    // constructor
    Shape()
    {
        _beginningXYPositions.xPosition = 0;
        _beginningXYPositions.yPosition = 0;
        _fillcolor = WHITE;
        _bordercolor = BLACK;
        _textcolor = WHITE;
        _radius = 8;
        _xradius = 8;
        _yradius = 8;
        _text = ((char *)"");
        _fontSize = 0;  // Default font size is 0.
        _numberOfTextLines = 0;  // This is the number of lines (separated by spaces) in the character string.
        _numberOfCharacters = 0;  // Default is empty character array.
    };
    
    // Destructor
    virtual ~Shape(){};
    
    //virtual functions
    virtual void draw() = 0;  // The subclass must define this function.
    virtual void setRandomProperties(uint32_t min = 150, uint32_t max = 800)  // The Subclass may override this function.
        {
            _beginningXYPositions.xPosition = (uint16_t)random (min, max);
            _beginningXYPositions.yPosition = (uint16_t)random (0, 450);
            _fillcolor = getRandomColor();
        }
    
    ///  Getting and Setting variables
    
    /*******************************************************************************************************************
    * This function sets the Beginning X & Y position for the shape.
    *******************************************************************************************************************/
    void setPosition(int16_t setBeginningXPosition, int16_t setBeginningYPosition)
        {
            _beginningXYPositions.xPosition = setBeginningXPosition;
            _beginningXYPositions.yPosition = setBeginningYPosition;
        }
    
    /*******************************************************************************************************************
    * This function gets the current X & Y position for the shape.
    *******************************************************************************************************************/
    TouchScreenPoints_t getPosition(void)
        {
            return _beginningXYPositions;
        }
    
    /*******************************************************************************************************************
    * This function sets the Beginning X & Y width & Height position for the shape.
    *******************************************************************************************************************/
    void setWidthHeight(int16_t setBeginningWidth, int16_t setBeginningHeight)
        {
            _width_height.width = setBeginningWidth;
            _width_height.height = setBeginningHeight;
        }
    
    /*******************************************************************************************************************
    * This function gets the current X & Y width & Height position for the triangle.
    *******************************************************************************************************************/
    WidthsAndHeights_t getWidthHeight(void)
        {
            return _width_height;
        }
    
    /*******************************************************************************************************************
     * This function sets the Vertex1 X & Y position for the triangle.
     *******************************************************************************************************************/
    void setVertex1Position(int16_t setVertex1XPosition, int16_t setVertex1YPosition)
        {
            _XYPointsvertex1.xPosition =  setVertex1XPosition;
            _XYPointsvertex1.yPosition =  setVertex1YPosition;
        }
    
    /*******************************************************************************************************************
    * This function gets the Vertex1 X & Y position for the triangle.
    *******************************************************************************************************************/
    TouchScreenPoints_t getVertex1Position(void)
        {
            return _XYPointsvertex1;
        }
    
    /*******************************************************************************************************************
    * This function sets the Vertex2 X & Y position for the triangle.
    *******************************************************************************************************************/
    void setVertex2Position(int16_t setVertex2XPosition, int16_t setVertex2YPosition)
    {
        _XYPointsvertex2.xPosition =  setVertex2XPosition;
        _XYPointsvertex2.yPosition =  setVertex2YPosition;
    }
    
    /*******************************************************************************************************************
    * This function gets the Vertex2 X & Y position for the triangle.
    *******************************************************************************************************************/
    TouchScreenPoints_t getVertex2Position(void)
        {
            return _XYPointsvertex2;
        }
    
    /*******************************************************************************************************************
    * This function sets the Vertex3 X & Y position for the triangle.
    *******************************************************************************************************************/
    void setVertex3Position(int16_t setVertex3XPosition, int16_t setVertex3YPosition)
    {
        _XYPointsvertex3.xPosition =  setVertex3XPosition;
        _XYPointsvertex3.yPosition =  setVertex3YPosition;
    }
    
    /*******************************************************************************************************************
    * This function gets the Vertex3 X & Y properties for the triangle.
    *******************************************************************************************************************/
    TouchScreenPoints_t getVertex3Position(void)
        {
            return _XYPointsvertex3;
        }
    
    /*******************************************************************************************************************
    * This function sets the LongAxis length and the ShortAxis length for the ellipse.
    *******************************************************************************************************************/
    void setEllLongShortLengths(int16_t setLongAxisLength, int16_t setShortAxisLength)
        {
            _LongLength_ShortLength.longAxisLength =  setLongAxisLength;
            _LongLength_ShortLength.shortAxisLength =  setShortAxisLength;
        }
    
    /*******************************************************************************************************************
     * This function gets the the LongAxis length and the ShortAxis length for the ellipse.
     *******************************************************************************************************************/
    LongAndShortAxis_t getEllLongShortLengths(void)
        {
            return _LongLength_ShortLength;
        }
    
    void setFillColor(uint16_t fillColor)
        {
            _fillcolor = fillColor;
        }

    uint16_t getFillColor(void)
        {
            return _fillcolor;
        }
    
    void setBorderColor(uint16_t borderColor)
        {
            _bordercolor = borderColor;
        }

    uint16_t getBorderColor()
        {
            return _bordercolor;
        }
    
    void setRadius(int16_t inputRadius)
        {
            _radius = inputRadius;
        }
    
    int16_t getRadius(void)
        {
            return _radius;
        }

    void setText(char *text)
        {
            _text = text;
            return;
        }
    
    char* getText(void)
        {
            return _text;
        }
    
    void setFontSize(int fontSize)
        {
            _fontSize = fontSize;
            return;
        }
    
    int getFontSize(void)
        {
            return _fontSize;
        }
    
    void setTextColor(uint16_t textColor)
        {
            _textcolor = textColor;
        }
    
    uint16_t getTextColor(void)
        {
            return _textcolor;
        }
    
    void setNumberOfTextLines(int numberOfTextLines)
        {
            _numberOfTextLines = numberOfTextLines;
        }
    
    int getNumberOfTextLines(void)
        {
            return _numberOfTextLines;
        }

    /*******************************************************************************************************************
     * This function sets the font type to be used.
     * Needs:
     *      bool: = True if external font in use.
     *              False if internal font in use.
     * Returns:
     *      Nothing
     *******************************************************************************************************************/
    void setInternal_ExternalFontType(bool external)
        {
            #if defined(CLASS_BUTTON_DEBUG_SHAPE)
                Serial.printf(" --- SHAPE::setInternal_ExternalFontType function - Now setting the Internal_ExternalFontType to: %u\n", external);
            #endif
            _Internal_ExternalFontType = external;
        }

    /*******************************************************************************************************************
     * This function gets the font type to be used.
     * Needs:
     *      Nothing
     * Returns:
     *      bool =  True if external font in use.
     *              False if internal font in use.
     *******************************************************************************************************************/
    bool getInternal_ExternalFontType(void)
        {
            return _Internal_ExternalFontType;
        }

protected:
    TouchScreenPoints_t _beginningXYPositions;  // This is a beginning X Position & Y Position Struct.
    WidthsAndHeights_t _width_height;  // This is a Width & Height Struct.
    LongAndShortAxis_t _LongLength_ShortLength;  // This is a Long Axis & Short Axis Struct.
    
    TouchScreenPoints_t _XYPointsvertex1;  // This is a X & Y position Struct.
    TouchScreenPoints_t _XYPointsvertex2;  // This is a X & Y position Struct.
    TouchScreenPoints_t _XYPointsvertex3;  // This is a X & Y position Struct.
    
    uint16_t _fillcolor;
    uint16_t _bordercolor;
    int16_t _radius;
    int16_t _xradius;
    int16_t _yradius;
    
    char * _text;  // This is a pointer to a character array.
    uint16_t _textcolor = BLACK;
    int _fontSize = 0;  // Default font size is 0.

    int _fontWidth = 8;  // Default is 8 wide by 16 high, same as RA8876 internal font scale = 1.
    int _fontHeight = 16;

    int16_t _externalFontXPosition, _externalFontYPosition;
    uint16_t _externalFontWidth, _externalFontHeight;

    uint16_t _currentXCursorPosition = 0;
    uint16_t _currentYCursorPosition = 0;

    bool _Internal_ExternalFontType = false;  // False if using internal Font, True if using External Font.
    int _numberOfTextLines = 0;  // This is the number of lines (separated by spaces) in the character string.
    int _numberOfCharacters = 0;  // Default is empty character array.
    int16_t _XCenterPosition;
    int16_t _YCenterPosition;
    
};


/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/*******************************************************************************************************************
* This Class draws a colored printing circle on the TFT Screen
*******************************************************************************************************************/
class Circle: public Shape 
{
public:
    
    /*******************************************************************************************************************
    * Default Constructor
    *******************************************************************************************************************/
    Circle();
    
    /*******************************************************************************************************************
    *                                           OverLoad Constructor
    * This Class draws a colored printing circle on the TFT Screen
    *
    * Needs:
    *   text:                   A pointer to some text.
    *   fontSize:               The RA8875 font size.
    *   textColor:              The RA8875 text Color.
    *   numberOfTextLines:      The number of lines of text to put into the Circle, if this is zero no text will be drawn.
    *   setBeginningXPosition:  A beginning X Position.
    *   setBeginningYPosition:  A beginning Y Position.
    *   radius:                 A radius for the Circle.
    *   fillColor:              A Fill Color for the Circle.
    *   borderColor:            A Border Color for the Circle.
    * Returns:
    *   A Circle Object.
    *******************************************************************************************************************/
    Circle(char *text, int fontSize, uint16_t textColor, int16_t numberOfTextLines, int16_t setBeginningXPosition, int16_t setBeginningYPosition, int16_t radius, uint16_t fillColor, uint16_t borderColor);
    
    /*******************************************************************************************************************
    * Destructor
    *******************************************************************************************************************/
    ~Circle();
    
    /*******************************************************************************************************************
    * This function actually draws the Circle on the TFT.
    *******************************************************************************************************************/
    void draw();
    
    void setRandomProperties(int32_t min=150, int32_t max=800);
    
private:
    char * _text;  // This is a pointer to a character array.

};


/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/*******************************************************************************************************************
* This Class draws a colored ellispe on the TFT Screen
*******************************************************************************************************************/
class Ellipse: public Shape
{
public:
    
    /*******************************************************************************************************************
    * Default Constructor
    *******************************************************************************************************************/
    Ellipse();
    
    /*******************************************************************************************************************
    *                                        OverLoad Constructor
    * Parameters Needed:
    *   text:                   A pointer to some text.
    *   fontSize:               The RA8875 font size.
    *   textColor:              The RA8875 text Color.
    *   numberOfTextLines:      The number of lines of text to put into the Circle.
    *   xCenter:                x location of the center of the ellipse
    *   yCenter:                y location of the center of the ellipse
    *   longAxis:               Size in pixels of the long axis
    *   shortAxis:              Size in pixels of the short axis
    *   fillColor:              RGB565 color
    *   borderColor:            RGB565 color.
    * Returns:
    *   A Ellipse Object.
    *******************************************************************************************************************/
    Ellipse(char *text, int fontSize, uint16_t textColor, int16_t numberOfTextLines, int16_t setBeginningXPosition, int16_t setBeginningYPosition, int16_t longAxis, int16_t shortAxis, uint16_t fillColor, uint16_t borderColor);
    
    /*******************************************************************************************************************
    *                                                   Destructor
    *******************************************************************************************************************/
    ~Ellipse();
    
    /*******************************************************************************************************************
    *
    *******************************************************************************************************************/
    void setRandomProperties(int32_t min=150, int32_t max=800);
    
    /*******************************************************************************************************************
    * This function actually draws the Ellipse on the TFT.
    *******************************************************************************************************************/
    void draw();
    
    /* Getting and Setting variables*/
    void setlongAxis(int16_t longAxis)
        {
            _longAxis = longAxis;
        }
    
    int16_t getlongAxis(void)
        {
            return _longAxis;
        }
    
    void setshortAxis(int16_t shortAxis)
        {
            _shortAxis = shortAxis;
        }
    
    int16_t getshortAxis(void)
        {
            return _shortAxis;
        }
    
    void setxCenter(int16_t xCenter)
        {
            _xCenter = xCenter;
        }
    
    int16_t getxCenter(void)
        {
            return _xCenter;
        }
    
    void setyCenter(int16_t yCenter)
        {
            _yCenter = yCenter;
        }
    
    int16_t getyCenter(void)
        {
            return _yCenter;
        }
    
private:
    char * _text;  // This is a pointer to a character array.
    int16_t _longAxis;
    int16_t _shortAxis;
    int16_t _xCenter;
    int16_t _yCenter;
};


/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/*******************************************************************************************************************
* This Class draws a colored printing Rectangle on the TFT Screen
*******************************************************************************************************************/
class Rectangle: public Shape
{
public:
    
    /*******************************************************************************************************************
    *                                           Default Constructor
    *******************************************************************************************************************/
    Rectangle();
    
    /*******************************************************************************************************************
    *                                               Over Ride Constructor
    * This constructor creates a rectangle where you specify, the size you specify, the fill color you specify, and the
    * Border you specify.
    * Then it puts the text you specify in the center of the box horizontally and vertically.
    *
    * Needs:
    *   text:                   A pointer to some text.
    *   fontSize:               The RA8875 font size.
    *   textColor:              The RA8875 text Color.
    *   numberOfTextLines:      The number of lines of text to put into the Circle, if zero no text will be drawn in the Rectangle.
    *   setBeginningXPosition:  A beginning X Position.
    *   setBeginningYPosition:  A beginning Y Position.
    *   Width:                  The Width (in pixels) of your Rectangle.
    *   Height:                 The Height (in pixels) of your Rectangle.
    *   fillColor:              A Fill Color for the Rectangle.
    *   borderColor:            A Border Color for the Rectangle.
    * Returns:
    *   A Rectangle Object.
    *******************************************************************************************************************/
    Rectangle(char *text, int fontSize, uint16_t textColor, int16_t numberOfTextLines, int16_t setBeginningXPosition, int16_t setBeginningYPosition, int16_t Width, int16_t Height, uint16_t fillColor, uint16_t borderColor);
    
    /*******************************************************************************************************************
    *                                               Destructor
    *******************************************************************************************************************/
    ~Rectangle();
    
    /*******************************************************************************************************************
    * This function actually draws the Rectangle on the TFT.
    *******************************************************************************************************************/
    void draw();
    
    /*******************************************************************************************************************
    * 
    *******************************************************************************************************************/
    void setRandomProperties(int16_t min = 150, int16_t max = 800);
    
private:
    char * _text;  // This is a pointer to a character array.
    
};


/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/*******************************************************************************************************************
* This Class creates a Round Rectangle.
*******************************************************************************************************************/
class RndRectangle: public Shape
{
public:
    
    /*******************************************************************************************************************
    *                                               Default Constructor
    *******************************************************************************************************************/
    RndRectangle();
    
    /*******************************************************************************************************************
    *                                               Over Ride Constructor
    * This constructor creates a Round Rectangle where you specify, the size you specify, the radius you specify,
    * the fill color you specify, and the border color you specify.
    *
    * Needs:
    *   text:                   A pointer to some text.
    *   fontSize:               The RA8875 font size.
    *   textColor:              The RA8875 text Color.
    *   numberOfTextLines:      The number of lines of text to put into the Round Rectangle, if zero no text will be drawn in the Rectangle.
    *   setBeginningXPosition:  A beginning X Position.
    *   setBeginningYPosition:  A beginning Y Position.
    *   Width:                  The Width (in pixels) of your Rectangle.
    *   Height:                 The Height (in pixels) of your Rectangle.
    *   radius:                 The radius of the rounded rectangle corners.
    *   fillColor:              A Fill Color for the Circle.
    *   borderColor:            A Border Color for the Circle.
    * Returns:
    *   A printing Rectangle Object.
    *******************************************************************************************************************/
    RndRectangle(char *text, int fontSize, bool Internal_ExternalFontType, uint16_t textColor, int16_t numberOfTextLines, int16_t setBeginningXPosition, int16_t setBeginningYPosition, int16_t Width, int16_t Height, int16_t Xradius, int16_t Yradius, uint16_t fillColor, uint16_t borderColor);
    
    /*******************************************************************************************************************
    *                                               Destructor
    *******************************************************************************************************************/
    ~RndRectangle();
    
    /*******************************************************************************************************************
    * This function actually draws the Round Rectangle on the TFT.
    *******************************************************************************************************************/
    void draw();
    
    /*******************************************************************************************************************
    *
    *******************************************************************************************************************/
    void setRandomProperties(int32_t min=150, int32_t max=800);
    
private:
    char * _text;  // This is a pointer to a character array.
    
};


/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/*******************************************************************************************************************
* This Class draws a colored Triangle on the TFT Screen.
*******************************************************************************************************************/
class Triangle : public Shape
{
public:
    
    /*******************************************************************************************************************
    *                                       Default Constructor
    *                                   The position is set by code.
    *******************************************************************************************************************/
    Triangle();
    
    /*******************************************************************************************************************
    *                                       Over Load Constructor
    * This Class draws a colored Triangle on the TFT Screen.  The 3 points of the triangle you specify.
    *
    * Needs:
    *   text:                   A pointer to some text.
    *   fontSize:               The RA8875 font size.
    *   textColor:              The RA8875 text Color.
    *   numberOfTextLines:      The number of lines of text to put into the Circle, Tif zero no text will be drawn in the Triangle.
    *   Three vertexes v1 x & y, v2 x & y, v3 x & y.
    *   fillColor:              A Fill Color for the Triangle.
    * Returns:
    *   A Triangle Object.
    *******************************************************************************************************************/
    Triangle(char *text, int fontSize, uint16_t textColor, int16_t numberOfTextLines, int16_t vertex1XPosition, int16_t vertex1YPosition, int16_t vertex2XPosition, int16_t vertex2YPosition, int16_t vertex3XPosition, int16_t vertex3YPosition , uint16_t fillColor);
    
    /*******************************************************************************************************************
    *                                               Destructor
    *******************************************************************************************************************/
    ~Triangle();
    
    /*******************************************************************************************************************
    * This function actually draws the Triangle on the TFT.
    *******************************************************************************************************************/
    void draw();
    
    /*******************************************************************************************************************
    * This function sets random points for the triangle.
    *******************************************************************************************************************/
    void setRandomProperties(int32_t min=150, int32_t max=800);
    
private:
    char * _text;  // This is a pointer to a character array.
    
};


/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/*ΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩΩ*/
/*******************************************************************************************************************
* This Class draws a colored Button with the shape of your choice (TRIANGLE, RECTANGLE, CIRCLE, ELLIPSE, RNDRECTANGLE)
* This constructor creates a rectangular button where you specify, the size you specify, and the uint16_t you specify.
* Then it puts the text you specify in the center of the box horizontally and vertically on the TFT Screen.
*******************************************************************************************************************/
class SelectableShapeButton: public Shape
{
public:
    
    /*******************************************************************************************************************
    *                                          Default Constructor
    *                                   X and Y position is set by code.
    *******************************************************************************************************************/
    SelectableShapeButton();
    
    /*******************************************************************************************************************
    *                                             Rectangle Over Ride Constructor
    * This constructor creates a selectable shape button where you specify, the size you specify, and the uint16_t you specify.
    * Then it puts the text you specify in the center of the box horizontally and vertically.
    *
    * Needs:
    *   buttonShape:            One of the enumerated shapes (TRIANGLE, RECTANGLE, CIRCLE, ELLIPSE, RNDRECTANGLE).
    *   text:                   A pointer to some text.
    *   setBeginningXPosition:  A beginning X Position.
    *   setBeginningYPosition:  A beginning Y Position.
    *   Width:                  The Width (in pixels) of your Rectangle.
    *   Height:                 The Height (in pixels) of your Rectangle.
    *   fontSize:               The RA8875 font size.
    *   numberOfTextLines:      The number of lines of text to put into the Circle, if zero no text will be drawn in the Rectangle.
    *   textColor:              The RA8875 text Color.
    *   fillColor:              A Fill Color for the Rectangle.
    *   borderColor:            A Border Color for the Rectangle.
    * Returns:
    *   A SelectableShapeButton Object.
    *******************************************************************************************************************/
    SelectableShapeButton(Figure_types buttonShape, char *text, int16_t setBeginningXPosition, int16_t setBeginningYPosition, int16_t Width, int16_t Height, int fontSize, int16_t numberOfTextLines, uint16_t textColor, uint16_t fillColor, uint16_t borderColor);
    
    
    /*******************************************************************************************************************
    *                                               Round Rectangle Over Ride Constructor
    * This constructor creates a rectangular button where you specify, the size you specify, and the colors you specify.
    * Then it puts the text you specify in the center of the box horizontally and vertically.
    *
    * Needs:
    *   buttonShape:            One of the enumerated shapes (TRIANGLE, RECTANGLE, CIRCLE, ELLIPSE, RNDRECTANGLE).
    *   text:                   A pointer to some text.
    *   setBeginningXPosition:  A beginning X Position.
    *   setBeginningYPosition:  A beginning Y Position.
    *   Width:                  The Width (in pixels) of your Rectangle.
    *   Height:                 The Height (in pixels) of your Rectangle.
    *   Xradius:                The XRadius of the Round Rectangle Corners.
    *   Yradius:                The YRadius of the Round Rectangle Corners.
    *   fontSize:               The RA8875 font size.
    *   numberOfTextLines:      The number of lines of text to put into the Circle, if zero no text will be drawn in the Rectangle.
    *   textColor:              The RA8875 text Color.
    *   fillColor:              A Fill Color for the Rectangle.
    *   borderColor:            A Border Color for the Rectangle.
    * Returns:
    *   A Button Object.
    *******************************************************************************************************************/
    SelectableShapeButton(Figure_types buttonShape, char *text, int16_t setBeginningXPosition, int16_t setBeginningYPosition, int16_t Width, int16_t Height, int16_t Xradius, int16_t Yradius, int fontSize, bool Internal_ExternalFontType, int16_t numberOfTextLines, uint16_t textColor, uint16_t fillColor, uint16_t borderColor);
    
    
    /*******************************************************************************************************************
    *                                               Circle Over Ride Constructor
    * This constructor creates a rectangular button where you specify, the size you specify, and the colors you specify.
    * Then it puts the text you specify in the center of the box horizontally and vertically.
    *
    * Needs:
    *   buttonShape:            One of the enumerated shapes (TRIANGLE, RECTANGLE, CIRCLE, ELLIPSE, RNDRECTANGLE).
    *   text:                   A pointer to some text.
    *   setBeginningXPosition:  A beginning X Position.
    *   setBeginningYPosition:  A beginning Y Position.
    *   radius:                 A radius for the Circle.
    *   fontSize:               The RA8875 font size.
    *   numberOfTextLines:      The number of lines of text to put into the Circle, if zero no text will be drawn in the Rectangle.
    *   textColor:              The RA8875 text Color.
    *   fillColor:              A Fill Color for the Rectangle.
    *   borderColor:            A Border Color for the Rectangle.
    * Returns:
    *   A Button Object.
    *******************************************************************************************************************/
    SelectableShapeButton(Figure_types buttonShape, char *text, int16_t setBeginningXPosition, int16_t setBeginningYPosition, int16_t radius, int fontSize, int16_t numberOfTextLines, uint16_t textColor, uint16_t fillColor, uint16_t borderColor);
    
    
    /*******************************************************************************************************************
    *                                               Ellipse Over Ride Constructor
    * This constructor creates a rectangular button where you specify, the size you specify, and the colors you specify.
    * Then it puts the text you specify in the center of the box horizontally and vertically.
    *
    * Needs:
    *   buttonShape:            One of the enumerated shapes (TRIANGLE, RECTANGLE, CIRCLE, ELLIPSE, RNDRECTANGLE).
    *   text:                   A pointer to some text.
    *   setBeginningXPosition:  x location of the center of the ellipse.
    *   setBeginningYPosition:  y location of the center of the ellipse.
    *   longAxis:               Size in pixels of the long axis.
    *   shortAxis:              Size in pixels of the short axis.
    *   fontSize:               The RA8875 font size.
    *   numberOfTextLines:      The number of lines of text to put into the Ellipse, if zero no text will be drawn in the Ellipse.
    *   textColor:              The RA8875 text Color.
    *   fillColor:              A Fill Color for the Rectangle.
    *   borderColor:            A Border Color for the Rectangle.
    * Returns:
    *   A Button Object.
    *******************************************************************************************************************/
    SelectableShapeButton(Figure_types buttonShape, char *text, int16_t setBeginningXPosition, int16_t setBeginningYPosition,int fontSize, int16_t longAxis, int16_t shortAxis, int16_t numberOfTextLines, uint16_t textColor, uint16_t fillColor, uint16_t borderColor);
    
    
    /*******************************************************************************************************************
    *                                               Triangle Over Ride Constructor
    * This constructor creates a rectangular button where you specify, the size you specify, and the colors you specify.
    * Then it puts the text you specify in the center of the box horizontally and vertically.
    *
    * Needs:
    *   buttonShape:            One of the enumerated shapes (TRIANGLE, RECTANGLE, CIRCLE, ELLIPSE, RNDRECTANGLE).
    *   text:                   A pointer to some text.
    *   Three vertexes:         v1 x & y, v2 x & y, v3 x & y.
    *   fontSize:               The RA8875 font size.
    *   numberOfTextLines:      The number of lines of text to put into the Ellipse, if zero no text will be drawn in the Ellipse.
    *   textColor:              The RA8875 text Color.
    *   fillColor:              A Fill Color for the Rectangle.
    * Returns:
    *   A SelectableShapeButton Object.
    *******************************************************************************************************************/
    SelectableShapeButton(Figure_types buttonShape, char *text, int16_t vertex1XPosition, int16_t vertex1YPosition, int16_t vertex2XPosition, int16_t vertex2YPosition, int16_t vertex3XPosition, int16_t vertex3YPosition , int fontSize, int16_t numberOfTextLines, uint16_t textColor, uint16_t fillColor);
    
    
    /*******************************************************************************************************************
     *                                               Destructor
     *******************************************************************************************************************/
    ~SelectableShapeButton();
    
    /*******************************************************************************************************************
     * This function actually draws the Button object on the TFT.
     *******************************************************************************************************************/
    void draw();
    
    /*******************************************************************************************************************
     * This function checks for a touch inside the boundaries of the Button.
     *   Needs:
     *       TouchScreenPoints Struct with xposition and yposition.
     *   Returns:
     *       On_Figure variable, which could be any of the following:
     *           ON_TRIANGLE,
     *           ON_RECT,
     *           ON_CIRCLE,
     *           ON_ELLIPSE,
     *           ON_RNDRECT,
     *           ERROR
     *******************************************************************************************************************/
    On_Figure OnTouch(TouchScreenPoints_t pos);
    
private:
    Figure_types _buttonShape;
    char * _text;  // This is a pointer to a character array.
    
    // These are for the triangle button.
    TouchScreenPoints_t XYPointsvertex1;
    TouchScreenPoints_t XYPointsvertex2;
    TouchScreenPoints_t XYPointsvertex3;
    
    TouchScreenPoints_t rectangle_pos;
    TouchScreenPoints_t triangle_pos1;
    TouchScreenPoints_t triangle_pos2;
    TouchScreenPoints_t triangle_pos3;
    TouchScreenPoints_t circle_pos;
    TouchScreenPoints_t ellipse_pos1;
    LongAndShortAxis_t ellipse_pos2;
    TouchScreenPoints_t rndrectangle_pos;
    
    On_Figure touch_on_figure;  // This variable tells you whether or not the buttons was pushed, On_Figure is an enumerated type.
    
    // Button Types.
    Rectangle *newRectbutton;
    RndRectangle *newRRectbutton;
    Circle *newCirbutton;
    Triangle *newTributton;
    Ellipse *newEllbutton;
};


#endif
