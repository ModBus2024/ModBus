#pragma once
#include<Core/pch.h>

#define MODBUS_FPS 85
#define MODBUS_MAIN_DELAYTIME 1/MODBUS_FPS

#define BYTE_MAX	0xFF
#define WORD_MAX	0xFFFF
#define DWORD_MAX	0xFFFFFFFF
#define QWORD_MAX	0xFFFFFFFFFFFFFFFF

// UI definition
#define MAIN_WINDOW_WIDTH 1300
#define MAIN_WINDOW_HEIGHT 800

/*-------------------- UI definition --------------------*/
struct stComponentFormat;
#define CSS_MAP std::unordered_map<std::string, std::string>
#define PROPERTY_MAP std::unordered_map<QString, stComponentFormat>

#define DEFAULT_STATE_STR "DEFAULT"
#define HOVER_STATE_STR "HOVER"
#define PRESSED_STATE_STR "PRESSED"
#define LOADING_STATE_STR "LOADING"
#define DISABLE_STATE_STR "DISABLE"

// Define image's extension
const std::string PNG_EXTEND = ".png";

class WidgetBase;
enum eLayoutDirection
{
	None = 0,
	Horizontal,
	Vertical,
	Grid
};

enum eOutSidePaddingIndex
{
	Top = 0,
	Left,
	Bottom,
	Right
};

struct stChildInfo
{
	std::string mId;
	WidgetBase* mChild;
	std::string mStyle;
	stChildInfo(const std::string& _id, WidgetBase* _child, const std::string& _style) :
		mId(_id),
		mChild(_child),
		mStyle(_style)
	{

	}
};

#ifndef _QML
struct stComponentFormat
{
    double mWidth;
    double mHeight;
    double mMoveX;
    double mMoveY;
    std::string mBackground[4];

    // For Image, Icon
    std::string mSource;

    // For Label
    std::string mFontFamily{""};
    std::string mFontSize{""};
    std::string mFontStyle{""};
    std::string mFontWeight{""};
    std::string mLineHeight{""};
    std::string mText{""};
    std::string mColor{""};

    stComponentFormat():
        mWidth(0),
        mHeight(0),
        mMoveX(0),
        mMoveY(0),
        mSource("")
    {
    }

    ~stComponentFormat()
    {
    }
};

#else
struct stComponentFormat
{
    QString mWidth{""};
    QString mHeight{""};
    QString mMoveX{""};
    QString mMoveY{""};

    // For Image, Icon
    QString mSource[4];

    // For Label
    QString mFontFamily{""};
    QString mFontSize{""};
    QString mFontStyle{""};
    QString mFontWeight{""};
    QString mLineHeight{""};
    QString mText{""};
    QString mColor{""};

    stComponentFormat()
    {
    }

    ~stComponentFormat()
    {
    }
};

#endif

enum class ecComponentType
{
	None,
	Button,
	Label,
	TextField,
	Frame,
	Window,
	Image,
    Scene,
	MAX
};

// Define all widget's available state
enum eState
{
	DEFAULT = 0,
	HOVER,
	PRESSED,
	LOADING,
	DISABLE
};

enum class ecHelperType
{
    Format = 0,
    MAX
};

/*---------------------------------------------------------*/

/*-------------------- Core definition --------------------*/
#define CSS_REGEX_RULE R"((\.[\w-]+)\s*\{((?:[^{}]|\{(?:[^{}]*|\{[^{}]*\})*\})*)\})"

enum class ecMethodId
{
	None = -1,
	System_Quit,
	Read_VoltAmpeValue,
	Read_RegisterAddress,
	Read_RegisterName,
	MAX
};

enum class ecReceiverId
{
	None = -1,
	Screen,
	Scene,
	Service
};

enum class ecEventRun
{
	None = -1,
	AddBack,
	AddFront,
	RunNow,
	SingleShot
};

enum class ecSceneId
{
	None = -1,
	Window_Main,
	Window_TCP,
	Window_Serial,
	MAX
};

enum class ecServiceType
{
	None = -1,
	System,
	MAX
};

enum MOD_ERROR
{
	E_ERROR = -1,
	E_OK	= 0
};
/*---------------------------------------------------------*/

template<typename T>
struct ModBusSize
{
	T m_width;
	T m_height;

	ModBusSize() : m_width(0), m_height(0) {}
	ModBusSize(const T& _width, const T& _height) : m_width (_width), m_height (_height) {}
	ModBusSize(const ModBusSize& _size)
	{
		m_width = _size.m_width;
		m_height = _size.m_height;
	}

	const ModBusSize& operator=(const ModBusSize& _size)
	{
		m_width = _size.m_width;
		m_height = _size.m_height;
		return *this;
	}

	bool operator==(const ModBusSize& _size)
	{
		return ((m_width == _size.m_width) && (m_height == _size.m_height));
	}

	bool operator!=(const ModBusSize& _size)
	{
		return ((m_width != _size.m_width) || (m_height != _size.m_height));
	}
};

#define SCREEN_SIZE ModBusSize<double>
template struct ModBusSize<double>;

// CoMod's function pointer definition
using COMOD_ALGORITHM_COMMON_SPLITSTRING = std::function<std::vector<std::string>(const std::string&, const char&)>;
using COMOD_ALGORITHM_COMMON_REPLACESUBSTRING = std::function<void(std::string&, const std::string&, const std::string&)>;
using COMOD_ALGORITHM_COMMON_ANGLETOCOORDINATE = std::function<std::string(const std::string&)>;
using COMOD_ALGORITHM_COMMON_STRINGTONUMBER = std::function<double(const std::string&)>;

extern std::string convertReceiverIdToString(const ecReceiverId& _receiverId);
