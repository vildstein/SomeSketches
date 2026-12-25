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
//		GstElement* source{nullptr};

//		GstElement* tee{nullptr};
		GstBus* bus{nullptr};
		GstMessage* msg{nullptr};

		GstElement* video_queue{nullptr};
//		GstElement* video_convert{nullptr};
//		GstElement* video_sink{nullptr};

//		GstElement* video_out_queue{nullptr};
//		GstElement* video_out{nullptr};
//		GstAppSink* video_out{nullptr};

		GstElement* audio_queue{nullptr};
		GstElement* audio_convert{nullptr};
		GstElement* audio_resample{nullptr};
		GstElement* audio_sink{nullptr};


		GstElement* rtsp_source{nullptr};
		GstElement* rtsp_depay{nullptr};		// Extracts H264 video from RTP packets
		GstElement* h264parse{nullptr};			// Parses H.264 streams
		GstElement* rtsp_264_decode{nullptr};	// OpenH264 video decoder
		GstElement* video_convert{nullptr};
		GstElement* caps_filter{nullptr};
		GstElement* app_sink{nullptr};


		GstElement* rtsp_extract{nullptr};

		GstElement* videoscale{nullptr};
		GstElement* videorate{nullptr};
//		GstElement* video_convert{nullptr};
//		GstElement* video_sink{nullptr};
		GMainLoop* main_loop{nullptr};

	} GstElemetsStruct;


	typedef struct _RtspElemetsStruct {
		GstElement* pipeline{nullptr};
		GstElement* rtsp_source_depay{nullptr};
		GstElement* rtsp_parse{nullptr};
		GstElement* rtsp_extract{nullptr};
		GstElement* rtsp_264_decode{nullptr};
		GstElement* videoscale{nullptr};
		GstElement* videorate{nullptr};
		GstElement* video_convert{nullptr};
		GstElement* video_sink{nullptr};

//		GstElement* tee{nullptr};
//		GstBus* bus{nullptr};
//		GstMessage* msg{nullptr};
//		GstElement* video_queue{nullptr};
//		GstElement* video_out_queue{nullptr};
//		GstElement* video_out{nullptr};
//		GstAppSink* video_out{nullptr};

//		GstElement* audio_queue{nullptr};
//		GstElement* audio_convert{nullptr};
//		GstElement* audio_resample{nullptr};
//		GstElement* audio_sink{nullptr};
//		GMainLoop* main_loop{nullptr};
		GMainLoop* main_loop{nullptr};
	} RtspElemetsStruct;


	Q_OBJECT
public:
	explicit GstHolder(QObject* parent = nullptr);
	virtual ~GstHolder();

	void startPlaying();

//	void setId(WId wid);

	void setDD(GstSample* sample);

	// inline GstPad* getVideoPad() const {
	// 	return videOutPad;
	// };

//	inline GstElement* getVideoSink() const {
//		return gData.video_sink;
//	};


signals:
//	static void errorRecieved();

	void frameRady(const QPixmap& img);

private:
	//void onErrorRecieve(GstBus * bus, GstMessage * msg, GstElemetsStruct* data);
	//void onStateChanged(GstElement * src, GstPad* new_pad, GstElemets* data);

	static void onPadAdded(GstElement * src, GstPad* new_pad, GstElemetsStruct* data);
	static void onErrorCallBack(GstBus * bus, GstMessage * msg, GstElemetsStruct* data);
	static void onEndOfStreamCallBack(GstBus * bus, GstMessage * msg, GstElemetsStruct* data);
	void onNewVideoData(GstElement* videoSink);
//	void proccessBinMessges(GstBus * bus, GstElement* pipeline);

	void func();


private:
	GstElemetsStruct gData;
	RtspElemetsStruct rtspData;
	GMainLoop* g_main_loop{nullptr};
//	QPixmap px;

	QLabel* lab{nullptr};
//	GstPad* videOutPad{nullptr};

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
