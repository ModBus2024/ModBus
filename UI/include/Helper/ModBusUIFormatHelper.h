#pragma once
#include<Helper/ModBusUIHelper.h>

class MOD_API ModBusUIFormatHelper : public ModBusUIHelper
{
public:
	ModBusUIFormatHelper(QWidget* parent = nullptr);
	virtual ~ModBusUIFormatHelper() = default;

	virtual bool onInitialize() override;
	virtual void onFinalize() override;
	virtual void onUpdate() override;

	MOD_FORCE_INLINE std::unordered_map<std::string, std::string> getCSSMap() const;
	MOD_FORCE_INLINE std::list<std::string> getButtons() const;
	MOD_FORCE_INLINE std::list<std::string> getTexts() const;
	MOD_FORCE_INLINE std::list<std::string> getFrames() const;

protected:
	bool loadCSSMap(const std::string& _CSSPath);

private:
	std::unordered_map<std::string, std::string> m_cssMap;
	std::list<std::string> m_Buttons;
	std::list<std::string> m_Texts;
	std::list<std::string> m_Frames;
	QFile* m_pCSSFile;
	QTextStream* m_pTextStream;
};