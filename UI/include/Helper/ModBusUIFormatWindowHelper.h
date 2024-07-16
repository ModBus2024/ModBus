#pragma once
#include<Helper/Interface/ModBusUIFormatHelper.h>
#include<Common/ModBusDef.h>

class MOD_API ModBusUIFormatWindowHelper : public ModBusUIFormatHelper
{
public:
	ModBusUIFormatWindowHelper(QWidget* _target = nullptr);
	virtual ~ModBusUIFormatWindowHelper() = default;

	virtual bool onInitialize(const std::string& _path = "") override;
	virtual void onFinalize() override;
	virtual void onUpdate() override;
	virtual void applyCSSFormatToTarget() override;
	stComponentFormat getMainFormat() const override;
	virtual std::string getStyleSheet() override;

private:
	// Methods to create stComponentFormat m_windowFormat
	bool convertStyleToWindowFormat(const std::string&);
	void setWindowFormat(std::vector<std::string>);

	// Methods to convert attributes in m_windowFormat from CSS to Qt language
	void convertCSSToQtFormat();
	std::string convertGradientColorToQStyle(const std::string&);

	// Methods to create new Qt-Style format through stComponentFormat m_windowFormat
	std::string createQtStyleSheet();

private:
	stComponentFormat m_windowFormat;
};