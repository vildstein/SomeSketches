#include <QLabel>
#include <QVBoxLayout>

#include "gstwidgettest.h"

GstWidgetTest::GstWidgetTest(QWidget *parent)
	: QWidget(parent)
{
	lbl = new QLabel;

	auto mainLay = new QVBoxLayout;
//	mainLay->addWidget(lbl);

//	lbl->setMinimumWidth(200);
//	lbl->setMinimumHeight(200);

	wid = new QWidget;
	mainLay->addWidget(lbl);
//	mainLay->addWidget(wid);
	setLayout(mainLay);

	resize(QSize(400, 400));
}

GstWidgetTest::~GstWidgetTest()
{
	delete wid;
}

WId GstWidgetTest::getId() const
{
	return wid->winId();
}

void GstWidgetTest::onFrameReady(const QPixmap& px)
{
	auto sz = lbl->size();
	auto newPx = px.scaled(sz, Qt::KeepAspectRatio);
	lbl->setPixmap(newPx);
	update();
}

