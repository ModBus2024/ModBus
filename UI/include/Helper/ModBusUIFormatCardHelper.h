#pragma once
#include<Helper/ModBusUIFormatHelper.h>

struct stCardFormat
{
	std::string mAlign_items;
	std::string mBackground;
	std::string mBackgroundColor;
	eLayoutDirection mLayoutDirection;
	int mLayoutInsidePadding;
	int* mLayoutOutsidePadding;
	std::string mBorderColor;
	std::string mBorderRadius;

	stCardFormat() :
		mAlign_items(""),
		mBackground(""),
		mBackgroundColor(""),
		mBorderColor(""),
		mBorderRadius(""),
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

	virtual bool onInitialize(const std::string& _path = "", const ecComponentType& _componentType = ecComponentType::None) override;
	virtual void onFinalize() override;
	virtual void onUpdate() override;

	std::list<std::string> getButtons() const;
	std::list<std::string> getTexts() const;
	std::string getFrames() const;

protected:
	void updateComponentList(const std::string&) override;
	bool convertStyleToCardFormat(const std::string&);
	bool applyCSSFormat(const stCardFormat&);
	void addToCardFormat(std::vector<std::string>, stCardFormat&);

private:
	std::list<std::string> m_Buttons;
	std::list<std::string> m_Texts;
	std::list<std::string> m_Icons;
	std::string m_CardStyle;
	std::string m_buttonInCardFormat;
	std::string m_textWrapperFormat;
	stCardFormat m_cardFormat;
	QFile* m_pCSSFile;
	ecComponentType m_componentType;
	QTextStream* m_pTextStream;
};