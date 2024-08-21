#pragma once
#include<Helper/Interface/ModBusUIHelper.h>

struct stComponentFormat;
class MOD_API ModBusUIFormatHelper : public ModBusUIHelper
{
public:
	ModBusUIFormatHelper(QWidget* _target = nullptr, WidgetBase* _ref = nullptr);
	virtual ~ModBusUIFormatHelper() = default;

	virtual bool onInitialize(const std::string& _path = "") override;
	virtual void onFinalize() override;
	virtual void onUpdate() override;

	CSS_MAP getCSSMap() const;
	virtual stComponentFormat getMainFormat() const = 0;
	virtual std::string getStyleSheet() = 0;
	virtual void applyCSSFormatToTarget() = 0;

protected:
	virtual void getMainComponentList() = 0;
	bool loadCSSMap(const std::string& _CSSPath);

protected:
	CSS_MAP m_cssMap;
	stComponentFormat m_format;
	std::string m_mainStyle;
	QFile* m_pCSSFile;
	QTextStream* m_pTextStream;
	COMOD_ALGORITHM_COMMON_SPLITSTRING splitStringFunc;
	COMOD_ALGORITHM_COMMON_REPLACESUBSTRING replaceSubStringFunc;
	COMOD_ALGORITHM_COMMON_ANGLETOCOORDINATE angleToCoordinateFunc;
	COMOD_ALGORITHM_COMMON_STRINGTONUMBER stringToNumberFunc;
};