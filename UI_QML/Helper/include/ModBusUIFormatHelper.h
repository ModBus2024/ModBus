#pragma once
#include<Interface/ModBusUIHelper.h>

struct stComponentFormat;
class MOD_API ModBusUIFormatHelper : public ModBusUIHelper
{
    Q_OBJECT
public:
    ModBusUIFormatHelper(QObject* parent = nullptr);
	virtual ~ModBusUIFormatHelper() = default;

	virtual bool onInitialize(const std::string& _path = "") override;
	virtual void onFinalize() override;
	virtual void onUpdate() override;

    CSS_MAP getCSSMap() const;

protected:
	bool loadCSSMap(const std::string&);
	void setTargetFormat(const std::vector<std::string>&);

protected:
	CSS_MAP m_cssMap;
    stComponentFormat m_format;
    std::string m_mainStyle;

    // File controls
	QFile* m_pCSSFile;
	QTextStream* m_pTextStream;

    // Supported APIs
	COMOD_ALGORITHM_COMMON_SPLITSTRING splitStringFunc;
	COMOD_ALGORITHM_COMMON_REPLACESUBSTRING replaceSubStringFunc;
	COMOD_ALGORITHM_COMMON_ANGLETOCOORDINATE angleToCoordinateFunc;
	COMOD_ALGORITHM_COMMON_STRINGTONUMBER stringToNumberFunc;
};
