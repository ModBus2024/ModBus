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
	MOD_FORCE_INLINE stComponentFormat getMainFormat() const { return m_format; }
	// This method get QSS style string from qss file (Contained in m_format)
	virtual bool getStyleSheet();
	// This method apply QSS style get in 'getStyleSheet' method
	virtual void activateStyleSheet();

protected:
	bool loadCSSMap(const std::string&);
	void setTargetFormat(const std::vector<std::string>&);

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