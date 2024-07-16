#pragma once
#include<Helper/Interface/ModBusUIFormatHelper.h>
#include<Common/ModBusDef.h>

class MOD_API ModBusUIFormatCardHelper : public ModBusUIFormatHelper
{
public:
	ModBusUIFormatCardHelper(QWidget* _target = nullptr);
	virtual ~ModBusUIFormatCardHelper() = default;

	virtual bool onInitialize(const std::string& _path = "") override;
	virtual void onFinalize() override;
	virtual void onUpdate() override;
	virtual void applyCSSFormatToTarget() override;

	stComponentFormat getMainFormat() const override;
	virtual std::string getStyleSheet() override;

protected:
	virtual void getMainComponentList() override;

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
	stComponentFormat m_cardFormat;
};