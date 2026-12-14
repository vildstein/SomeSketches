#include "gstwidgettest.h"
#include "gstholder.h"

#include <QApplication>
//#include <QTimer>

int main(int argc, char *argv[])
{
	QApplication a(argc, argv);
//	a.connect(&a, SIGNAL(lastWindowClosed()), &a, SLOT(quit()));

	auto w = new GstWidgetTest;

	w->setAttribute(Qt::WA_DeleteOnClose);
	w->show();

	auto gs = new GstHolder;
	QObject::connect(w, &QWidget::destroyed, gs, &GstHolder::deleteLater);
	QObject::connect(gs, &GstHolder::frameRady, w, &GstWidgetTest::onFrameReady, Qt::QueuedConnection);

	gs->startPlaying();
//	gs.setId(w.getId());
	auto res = a.exec();

	return res;
}
