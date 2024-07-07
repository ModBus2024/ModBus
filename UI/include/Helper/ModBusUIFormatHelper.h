#pragma once
#include<Helper/ModBusUIHelper.h>

class MOD_API ModBusUIFormatHelper : public ModBusUIHelper
{
public:
	ModBusUIFormatHelper(QWidget* _target = nullptr);
	virtual ~ModBusUIFormatHelper() = default;

	virtual bool onInitialize(const std::string& _path = "", const ecComponentType& _componentType=ecComponentType::None) override;
	virtual void onFinalize() override;
	virtual void onUpdate() override;

	std::unordered_map<std::string, std::string> getCSSMap() const;

protected:
	virtual void updateComponentList(const std::string&) = 0;
	bool loadCSSMap(const std::string& _CSSPath);

protected:
	std::unordered_map<std::string, std::string> m_cssMap;
	QFile* m_pCSSFile;
	ecComponentType m_componentType;
	QTextStream* m_pTextStream;
};