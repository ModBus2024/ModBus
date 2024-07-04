#pragma once
#include<Helper/ModBusUIHelper.h>

class MOD_API ModBusUIFormatHelper : public ModBusUIHelper
{
public:
	ModBusUIFormatHelper(QWidget* parent = nullptr);
	virtual ~ModBusUIFormatHelper() = default;

	virtual bool onInitialize(const std::string& _path = "") override;
	virtual void onFinalize() override;
	virtual void onUpdate() override;

	std::unordered_map<std::string, std::string> getCSSMap() const;
	std::list<std::string> getButtons() const;
	std::list<std::string> getTexts() const;
	std::list<std::string> getFrames() const;

protected:
	void updateComponentList(const std::string&);
	bool loadCSSMap(const std::string& _CSSPath);

private:
	std::unordered_map<std::string, std::string> m_cssMap;
	std::list<std::string> m_Buttons;
	std::list<std::string> m_Texts;
	std::list<std::string> m_Frames;
	std::string m_buttonInCardFormat;
	std::string m_textWrapperFormat;
	QFile* m_pCSSFile;
	QTextStream* m_pTextStream;
};