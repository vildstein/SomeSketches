#ifndef GSTWIDGETTEST_H
#define GSTWIDGETTEST_H

#include <QWidget>

class QLabel;

class GstWidgetTest : public QWidget
{
	Q_OBJECT

public:
	GstWidgetTest(QWidget *parent = nullptr);
	~GstWidgetTest();

	WId getId() const;

	void onFrameReady(const QPixmap& px);

private:
	QWidget* wid{nullptr};
	QLabel* lbl{nullptr};
};
#endif // GSTWIDGETTEST_H
