#pragma once
#include<Interface/ModBusUIHelper.h>

struct stComponentFormat;
class MOD_API ModBusUIFormatHelper : public ModBusUIHelper
{
    Q_OBJECT

public:
    enum ePropertyIndex
    {
        Move,
        X,
        Y,
        Width,
        Height,
        Source,
        Source_Hover, // Only used to setFormat (Not used to get)
        FontFamily,
        FontSize,
        FontStyle,
        FontWeight,
        LineHeight,
        Text,
        Color,
        Spacing,
        Padding,
        Type
    };

    enum eStateConnectButton
    {
        CONNECT_DEFAULT,
        CONNECT_HOVER,
        CONNECT_LOADING,
        DISCONNECT_DEFAULT,
        DISCONNECT_HOVER
    };

    enum eReadMode
    {
        READMODE_MANUALLY,
        READMODE_PERIOD
    };

    enum ePadding
    {
        TOP_PADDING,
        LEFT_PADDING,
        BOTTOM_PADDING,
        RIGHT_PADDING
    };

    enum eUpdateValueButtonState
    {
        UPDATE_STATE_CONNECTED,
        UPDATE_STATE_CONNECTED_PERIOD,
        UPDATE_STATE_STARTED,
        UPDATE_STATE_DISABLED_PERIOD,
        UPDATE_STATE_DISABLED
    };

    Q_ENUM(ePropertyIndex)
    Q_ENUM(eState)
    Q_ENUM(eStateConnectButton)
    Q_ENUM(ePadding)
    Q_ENUM(eUpdateValueButtonState)
    Q_ENUM(eReadMode)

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
     * @param[in] _componentId: Component's id that want to collect property
     * @param[in] _propId: Property Index that want to collect (Ex: X, Y, FontFamily, Text, ...)
     * @param[in] _state: State of component (Only need with property 'Source)
     *                  -> With property "Source", there is 5 state (DEFAULT, HOVER, PRESSED, LOADING, DISSABLED)
     * @param[out] Return specified property value of component
    */
    Q_INVOKABLE QString getProperty(const QString& _componentId, const int& _propId, const int& _state=DEFAULT);

    /*
     * This method is available in QML -> Used to get padding value of specified component
     * @param[in] _componentId: Component's id that want to collect property
     * @param[in] _paddingId: Padding Index that want to collect (Ex: TOP, LEFT, BOTTOM, RIGHT)
     * @param[out] return padding value of specified Padding Index
    */
    Q_INVOKABLE double getPadding(const QString& _componentId, const int& _paddingId);

    /*
     * This method is available in QML -> Used to get window size (From Figma)
     * @param[in] _sizeId: Size Id that want to collect: 0 is Width, 1 is Height
     * @param[out] return specified size base on Size Id
    */
    Q_INVOKABLE double getWindowSize(const int& _sizeId);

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

private:
    std::unordered_map<std::string, int> StyleToIndexMap =
    {
        {"width", ePropertyIndex::Width},
        {"height", ePropertyIndex::Height},
        {"move", ePropertyIndex::Move},
        {"move", ePropertyIndex::Move},
        {"color", ePropertyIndex::Color},
        {"font-family", ePropertyIndex::FontFamily},
        {"font-size", ePropertyIndex::FontSize},
        {"font-style", ePropertyIndex::FontStyle},
        {"font-weight", ePropertyIndex::FontWeight},
        {"line-height", ePropertyIndex::LineHeight},
        {"text", ePropertyIndex::Text},
        {"source", ePropertyIndex::Source},
        {"source-hover", ePropertyIndex::Source_Hover},
        {"padding", ePropertyIndex::Padding},
        {"type", ePropertyIndex::Type},
        {"spacing", ePropertyIndex::Spacing}
    };
};
