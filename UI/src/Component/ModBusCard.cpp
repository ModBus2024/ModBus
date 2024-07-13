#include<Component/Interface/ModBusCard.h>

ModBusCard::ModBusCard(QWidget* parent, Qt::WindowFlags f) :
	QFrame(parent, f),
	m_pFormatHelper(nullptr),
	m_pLayoutHelper(nullptr)
{

}
