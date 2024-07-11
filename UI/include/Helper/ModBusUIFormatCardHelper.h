#pragma once
#include<Helper/Interface/ModBusUIFormatHelper.h>
#include<Common/ModBusDef.h>

struct stCardFormat
{
	std::string mAlign_items;
	std::string mBackground;
	std::string mBackgroundColor;
	eLayoutDirection mLayoutDirection;
	int mLayoutInsidePadding;
	int* mLayoutOutsidePadding;
	std::string mBorderColor;
	std::string mBorderColorGradient;
	std::string mBorderRadius;

	stCardFormat() :
		mAlign_items(""),
		mBackground(""),
		mBackgroundColor(""),
		mBorderColor(""),
		mBorderRadius(""),
		mBorderColorGradient(""),
		mLayoutDirection(Horizontal),
		mLayoutInsidePadding(0)
	{
		mLayoutOutsidePadding = (int*)calloc(4, sizeof(int));
	}

	~stCardFormat()
	{
		free(mLayoutOutsidePadding);
	}

	std::string exportStyleSheet();
};

class MOD_API ModBusUIFormatCardHelper : public ModBusUIFormatHelper
{
public:
	ModBusUIFormatCardHelper(QWidget* _target = nullptr);
	virtual ~ModBusUIFormatCardHelper() = default;

	virtual bool onInitialize(const std::string& _path = "") override;
	virtual void onFinalize() override;
	virtual void onUpdate() override;
	virtual void applyCSSFormatToTarget() override;

	std::list<std::string> getButtons() const;
	std::list<std::string> getTexts() const;
	std::string getFrames() const;
	stCardFormat getCardFormat() const;
	std::string getStyleSheet();

protected:
	void updateComponentList(const std::string&) override;

private:
	// Methods to create stCardFormat m_cardFormat
	bool convertStyleToCardFormat(const std::string&);
	void setCardFormat(std::vector<std::string>);

	// Methods to convert attributes in m_cardFormat from CSS to Qt language
	void convertCSSToQtFormat();
	std::string convertGradientColorToQStyle(const std::string&);

	// Methods to create new Qt-Style format through stCardFormat m_cardFormat
	std::string createQtStyleSheet();

private:
	std::list<std::string> m_Buttons;
	std::list<std::string> m_Texts;
	std::list<std::string> m_Icons;
	std::string m_CardStyle;
	std::string m_buttonInCardFormat;
	std::string m_textWrapperFormat;
	stCardFormat m_cardFormat;
	COMOD_ALGORITHM_COMMON_SPLITSTRING splitStringFunc;
	COMOD_ALGORITHM_COMMON_REPLACESUBSTRING replaceSubStringFunc;
	COMOD_ALGORITHM_COMMON_ANGLETOCOORDINATE angleToCoordinateFunc;
	COMOD_ALGORITHM_COMMON_STRINGTONUMBER stringToNumberFunc;
};