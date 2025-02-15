#pragma once
#include<Interface/ModBusUIHelper.h>

struct stComponentFormat;
class MOD_API ModBusUIFormatHelper : public ModBusUIHelper
{
    Q_OBJECT

public:
    enum PropertyIndex
    {
        X,
        Y,
        Width,
        Height,
        Source,
        FontFamily,
        FontSize,
        FontStyle,
        FontWeight,
        LineHeight,
        Text,
        Color
    };

    enum State
    {
        DEFAULT,
        HOVER,
        PRESSED,
        LOADING,
        DISABLE
    };

    enum Padding
    {
        TOP_PADDING,
        LEFT_PADDING,
        DOWN_PADDING,
        RIGHT_PADDING
    };

    Q_ENUM(PropertyIndex)
    Q_ENUM(State)
    Q_ENUM(Padding)

    ModBusUIFormatHelper(QObject* parent = nullptr);
	virtual ~ModBusUIFormatHelper() = default;

	virtual bool onInitialize(const std::string& _path = "") override;
	virtual void onFinalize() override;
	virtual void onUpdate() override;

    // Read + Load properties stored in _filePath (.css)
    bool loadProperty(const std::string&);
    CSS_MAP getCSSMap() const;

    /*
     * This method is available in QML -> Used to get property of specified component
     * @param _componentId: Component's id that want to collect property
     * @param _propId: Property Index that want to collect (Ex: X, Y, FontFamily, Text, ...)
     * @param _state: State of component (Only need with property 'Source)
     *                  -> With property "Source", there is 5 state (DEFAULT, HOVER, PRESSED, LOADING, DISSABLED)
    */
    Q_INVOKABLE QString getValue(const QString& _componentId, const int& _propId, const int& _state=DEFAULT);

protected:
    bool loadCSSMap(const std::string&);
	void setTargetFormat(const std::vector<std::string>&);

protected:
	CSS_MAP m_cssMap;
    stComponentFormat m_format;

    // File controls
	QFile* m_pCSSFile;
	QTextStream* m_pTextStream;

    // Supported APIs
	COMOD_ALGORITHM_COMMON_SPLITSTRING splitStringFunc;
    COMOD_ALGORITHM_COMMON_REPLACESUBSTRING replaceSubStringFunc;
	COMOD_ALGORITHM_COMMON_STRINGTONUMBER stringToNumberFunc;

    // Maping component's id with its own property
    PROPERTY_MAP m_propertyMap;
};
