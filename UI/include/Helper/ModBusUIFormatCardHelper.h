#pragma once
#include<Helper/ModBusUIFormatHelper.h>

struct stCardFormat
{
	std::string mAlign_items;
	std::string mBackground;
	std::string mBackgroundColor;
	eLayoutDirection mLayoutDirection;
	std::string mBorderColor;
	std::string mBorderRadius;

	stCardFormat() :
		mAlign_items(""),
		mBackground(""),
		mBackgroundColor(""),
		mBorderColor(""),
		mBorderRadius(""),
		mLayoutDirection(Horizontal)
	{

	}

	std::string exportStyleSheet();
};

class MOD_API ModBusUIFormatCardHelper : public ModBusUIFormatHelper
{
public:
	ModBusUIFormatCardHelper(QWidget* parent = nullptr);
	virtual ~ModBusUIFormatCardHelper() = default;

	virtual void onFinalize() override;
	virtual void onUpdate() override;

	std::list<std::string> getButtons() const;
	std::list<std::string> getTexts() const;
	std::string getFrames() const;

protected:
	void updateComponentList(const std::string&) override;

private:
	std::unordered_map<std::string, std::string> m_cssMap;
	std::list<std::string> m_Buttons;
	std::list<std::string> m_Texts;
	std::list<std::string> m_Icons;
	std::string m_Frames;
	std::string m_buttonInCardFormat;
	std::string m_textWrapperFormat;
	QFile* m_pCSSFile;
	ecComponentType m_componentType;
	QTextStream* m_pTextStream;
};