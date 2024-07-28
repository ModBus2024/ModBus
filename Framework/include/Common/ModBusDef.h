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
#define CSS_REGEX_RULE R"(([^{}]+)\{([^{}]+)\})" 
#define CSS_MAP std::unordered_map<std::string, std::string>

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
	Bottom,
	Left,
	Right
};

struct stLayout
{
	std::string mName{ "" };
	eLayoutDirection mDirection{ Horizontal };
	std::list<QWidget*> mChildComponent;
};

struct stImageFormat
{
	double mWidth;
	double mHeight;
	double* mPadding; // Padding array: {top, left, down, right}
	std::string sUrl;

	stImageFormat() :
		mWidth(0),
		mHeight(0),
		sUrl("")
	{
		mPadding = (double*)calloc(4, sizeof(double)); // Init all value of padding is zero
	}

	~stImageFormat()
	{
		free(mPadding);
	}
};

struct stComponentFormat
{
	eLayoutDirection mLayoutDirection;
	int mLayoutInsidePadding;
	int* mLayoutOutsidePadding;
	int mWidth;
	int mHeight;
	std::string mAlign_items;
	std::string mBackground;
	std::string mBackgroundColor;
	std::string mBackgroundSize;
	std::string mBackgroundPosition;
	std::string mBorderColor;
	std::string mBorderColorGradient;
	std::string mBorderRadius;
	std::string mBGUrl;
	std::string mStroke;
	std::string mStrokeWidth;

	stComponentFormat():
		mAlign_items(""),
		mBackground(""),
		mBackgroundColor(""),
		mBorderColor(""),
		mBorderRadius(""),
		mBorderColorGradient(""),
		mBackgroundSize(""),
		mBackgroundPosition(""),
		mStroke(""),
		mStrokeWidth(""),
		mLayoutDirection(Horizontal),
		mLayoutInsidePadding(0),
		mBGUrl(""),
		mWidth(0),
		mHeight(0)
	{
		mLayoutOutsidePadding = (int*)calloc(4, sizeof(int));
	}

	~stComponentFormat()
	{
		free(mLayoutOutsidePadding);
	}
};

enum class ecComponentType
{
	None,
	Style_Button,
	Normal_Button,
	Label,
	TextField,
	Card,
	Window,
	TextImage,
	Icon,
	MAX
};

/*---------------------------------------------------------*/

/*-------------------- Core definition --------------------*/
#define CSS_REGEX_RULE R"(([^{}]+)\{([^{}]+)\})" 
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
