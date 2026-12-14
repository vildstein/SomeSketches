#ifndef GSTHOLDER_H
#define GSTHOLDER_H

#include <QObject>
#include <QPixmap>
#include "qwindowdefs.h"

typedef struct _GstElement GstElement;
typedef struct _GstElementClass GstElementClass;
typedef struct _GstMessage GstMessage;
typedef struct _GstBus GstBus;
typedef struct _GstBusPrivate GstBusPrivate;
typedef struct _GstBusClass GstBusClass;
typedef struct _GMainLoop GMainLoop;
typedef struct _GstSample GstSample;
typedef struct _GstAppSink GstAppSink;

typedef struct _GstPad GstPad;

class QLabel;

class GstHolder : public QObject
{
	typedef struct _GstElemetsStruct {
		GstElement* pipeline{nullptr};
		GstElement* source{nullptr};

//		GstElement* tee{nullptr};

		GstBus* bus{nullptr};
		GstMessage* msg{nullptr};

		GstElement* video_queue{nullptr};
		GstElement* video_convert{nullptr};
		GstElement* video_sink{nullptr};

		GstElement* video_out_queue{nullptr};
		GstElement* video_out{nullptr};
//		GstAppSink* video_out{nullptr};

		GstElement* audio_queue{nullptr};
		GstElement* audio_convert{nullptr};
		GstElement* audio_resample{nullptr};
		GstElement* audio_sink{nullptr};



		GMainLoop* main_loop{nullptr};
	} GstElemetsStruct;

	Q_OBJECT
public:
	explicit GstHolder(QObject* parent = nullptr);
	virtual ~GstHolder();

	void startPlaying();

	void setId(WId wid);

	void setDD(GstSample* sample);

	inline GstPad* getVideoPad() const {
		return videOutPad;
	};

	inline GstElement* getVideoSink() const {
		return gData.video_sink;
	};


signals:
//	static void errorRecieved();

	void frameRady(const QPixmap& img);

private:
	//void onErrorRecieve(GstBus * bus, GstMessage * msg, GstElemetsStruct* data);
	//void onStateChanged(GstElement * src, GstPad* new_pad, GstElemets* data);

	static void onStateChanged(GstElement * src, GstPad* new_pad, GstElemetsStruct* data);
	static void onErrorCallBack(GstBus * bus, GstMessage * msg, GstElemetsStruct* data);
	static void onEndOfStreamCallBack(GstBus * bus, GstMessage * msg, GstElemetsStruct* data);
	void onNewVideoData(GstElement* videoSink);
//	void proccessBinMessges(GstBus * bus, GstElement* pipeline);

	void func();


private:
	GstElemetsStruct gData;
//	QPixmap px;

	QLabel* lab{nullptr};
	GstPad* videOutPad{nullptr};

	//auto ptr = &GstHolder::onEndOfStreamCallBack;


	template<std::size_t N>
	struct MyAllocator
	{
		char data[N];
		void* p;
		std::size_t sz;
		MyAllocator() : p(data), sz(N) {}
		template<typename T>
		T* aligned_alloc(std::size_t a = alignof(T))
		{
			if (std::align(a, sizeof(T), p, sz))
			{
				T* result = reinterpret_cast<T*>(p);
				p = (uchar*)p + sizeof(T);
				sz -= sizeof(T);
				return result;
			}
			return nullptr;
		}
	};

};



#endif
