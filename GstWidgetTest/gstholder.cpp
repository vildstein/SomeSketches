
#include "gstholder.h"

#include <gst/gst.h>
#include <glib.h>
#include <gst/app/gstappsink.h>
#include <gst/video/videooverlay.h>
#include <gst/gstmemory.h>
#include <QApplication>

#include <QImage>
#include <QDebug>

#include <QLabel>
//#include <QMutex>

#include <QTimer>

#define CHUNK_SIZE 1024

void onEos() {
	qInfo() << "finish" << "finish";
}


/* Functions below print the Capabilities in a human-friendly format */
static gboolean
print_field (GQuark field, const GValue * value, gpointer pfx)
{
  gchar *str = gst_value_serialize (value);

  g_print ("%s  %15s: %s\n", (gchar *) pfx, g_quark_to_string (field), str);
  g_free (str);
  return TRUE;
}


static void print_caps (const GstCaps * caps, const gchar * pfx)
{
	guint i;

	g_return_if_fail (caps != NULL);
	if (gst_caps_is_any (caps)) {
		g_print ("%sANY\n", pfx);
		return;
	}

	if (gst_caps_is_empty (caps)) {
		g_print ("%sEMPTY\n", pfx);
		return;
	}

	for (i = 0; i < gst_caps_get_size (caps); i++) {
		GstStructure *structure = gst_caps_get_structure (caps, i);
		g_print ("%s%s\n", pfx, gst_structure_get_name (structure));
		gst_structure_foreach (structure, print_field, (gpointer) pfx);
	}
}


static void print_pad_templates_information (GstElementFactory * factory)
{
	const GList *pads;
	GstStaticPadTemplate *padtemplate;

	g_print ("Pad Templates for %s:\n", gst_element_factory_get_longname (factory));

	if (!gst_element_factory_get_num_pad_templates (factory)) {
		g_print ("  none\n");
		return;
	}

	pads = gst_element_factory_get_static_pad_templates (factory);

	while (pads) {
		padtemplate = (GstStaticPadTemplate*) pads->data;
		pads = g_list_next (pads);

	if (padtemplate->direction == GST_PAD_SRC)
	  g_print ("  SRC template: '%s'\n", padtemplate->name_template);
	else if (padtemplate->direction == GST_PAD_SINK)
	  g_print ("  SINK template: '%s'\n", padtemplate->name_template);
	else
	  g_print ("  UNKNOWN!!! template: '%s'\n", padtemplate->name_template);

	if (padtemplate->presence == GST_PAD_ALWAYS)
	  g_print ("    Availability: Always\n");
	else if (padtemplate->presence == GST_PAD_SOMETIMES)
	  g_print ("    Availability: Sometimes\n");
	else if (padtemplate->presence == GST_PAD_REQUEST)
	  g_print ("    Availability: On request\n");
	else
	  g_print ("    Availability: UNKNOWN!!!\n");

	if (padtemplate->static_caps.string) {
	  GstCaps *caps;

	  g_print ("    Capabilities:\n");
	  caps = gst_static_caps_get (&padtemplate->static_caps);
	  print_caps (caps, "      ");
	  gst_caps_unref (caps);
	}

	g_print ("\n");
  }
}

static void print_pad_capabilities (GstElement * element, gchar * pad_name)
{
	GstPad *pad = NULL;
	GstCaps *caps = NULL;

	/* Retrieve pad */
	pad = gst_element_get_static_pad (element, pad_name);

	if (!pad) {
		g_printerr ("Could not retrieve pad '%s'\n", pad_name);
		return;
	}

	/* Retrieve negotiated caps (or acceptable caps if negotiation is not finished yet) */
	caps = gst_pad_get_current_caps (pad);

	if (!caps)
		caps = gst_pad_query_caps (pad, NULL);

	/* Print and free */
	g_print ("Caps for the %s pad:\n", pad_name);

	print_caps (caps, "      ");
	gst_caps_unref (caps);
	gst_object_unref (pad);
}


std::function<void(GstElement* videoSink)> f_display_42;// = []() { print_num(42); };

void onNew(/*GstAppSink* self,*/ GstElement* videoSink, GstHolder* hldr) {

//	GstCaps* caps = gst_app_sink_get_caps(self);

	GstSample* sample = NULL;
	GstPad *pad = NULL;
	GstCaps *caps = NULL;

//	auto hldrPad = hldr->getVideoPad();
//	auto vidSnk = hldr->getVideoSink();

//	sample = gst_app_sink_pull_sample(self);
//	pad = gst_element_get_static_pad (videoSink, "sink");
	//caps = gst_pad_get_current_caps (pad);
//	caps = gst_pad_get_current_caps (hldrPad);

//	Q_ASSERT(vidSnk == videoSink);
	//Q_ASSERT(hldrPad == pad);
//	Q_ASSERT(caps != NULL);

//	gchar *name;
//	name = gst_pad_get_name (pad);
//	g_print ("A new pad %s was created\n", name);
//	g_free (name);

	g_signal_emit_by_name (videoSink, "pull-sample", &sample);
//	sample = gst_app_sink_pull_sample(self);

	if (sample != NULL) {
		hldr->setDD(sample);
	}
	// mem free
	gst_sample_unref (sample);


//	gst_app_sink_pull_sample(sink);
//	g_signal_emit_by_name (sink, "pull-sample", &sample);

//	qInfo() << "new" << "new\n";

//	if (sample) {
		/* The only thing we do in this example is print a * to indicate a received buffer */
//		g_print ("*");
//		hldr->setDD(sample);
//		gst_sample_unref (sample);
//		return GST_FLOW_OK;
//	  }

//	  return GST_FLOW_FLUSHING;
}

GstHolder::GstHolder(QObject* parent) : QObject(parent)
{
	int argc = 1;

	memset (&gData, 0, sizeof (gData));

	gst_init(&argc, nullptr);

	/* Create the elements */
	gData.pipeline = gst_pipeline_new ("pipeline");

	gData.rtsp_source = gst_element_factory_make("rtspsrc", "source");
	gData.rtsp_depay = gst_element_factory_make("rtph264depay", "depay");
	gData.h264parse = gst_element_factory_make("h264parse", "h264parse");
	gData.rtsp_264_decode = gst_element_factory_make("openh264dec", "decoder");
	gData.video_convert = gst_element_factory_make("videoconvert", "video_convert");
	gData.caps_filter = gst_element_factory_make("capsfilter", "caps_filter");
	gData.app_sink = gst_element_factory_make("appsink", "app_sink");

	g_main_loop = g_main_loop_new (NULL, FALSE);
	gData.main_loop = g_main_loop;


	if (!gData.pipeline ||
		!gData.rtsp_source ||
		!gData.rtsp_depay ||
		!gData.h264parse ||
		!gData.rtsp_264_decode ||
		!gData.video_convert ||
		!gData.caps_filter ||
		!gData.app_sink ||
		!gData.main_loop) {
		g_printerr ("Not all elements could be created.\n");
	}

//	gData.source = gst_element_factory_make ("uridecodebin", "source");
//	gData.source = gst_element_factory_make("rtspsrc", "source");
//	gData.tee = gst_element_factory_make("tee", "tee");

//	gData.video_queue = gst_element_factory_make ("queue", "video_queue");
//	gData.video_convert = gst_element_factory_make("videoconvert", "video_convert");
//	gData.video_sink = gst_element_factory_make("autovideosink", "video_sink" );
//	gData.video_sink = gst_element_factory_make ("xvimagesink", "video_sink");
//	gData.video_sink = gst_element_factory_make ("appsink", "app_sink");

//	gData.video_out_queue = gst_element_factory_make ("queue", "app_queue");
//	gData.video_convert = gst_element_factory_make("videoconvert", "video_convert");
//	gData.video_sink = gst_element_factory_make("autovideosink", "video_sink" );
//	gData.video_out = gst_element_factory_make ("appsink", "app_sink");

//	gData.audio_queue = gst_element_factory_make ("queue", "audio_queue");
//	gData.audio_convert = gst_element_factory_make ("audioconvert", "audio_convert");
//	gData.audio_resample = gst_element_factory_make ("audioresample", "audio_resample");
//	gData.audio_sink = gst_element_factory_make ("autoaudiosink", "audio_sink" );


// 	if (!gData.pipeline ||
// 		!gData.source ||
// //		!gData.tee ||

// //		!gData.video_queue ||
// //		!gData.video_convert ||
// //		!gData.video_sink ||

// 		!gData.audio_queue ||
// 		!gData.audio_convert ||
// 		!gData.audio_resample ||
// 		!gData.audio_sink ||

// 		!gData.video_out_queue ||
// 		!gData.video_convert ||
// 		!gData.video_sink ||
// 		!gData.video_out ||

// 		!g_main_loop) {

// 		g_printerr ("Not all elements could be created.\n");
// 	}

//	auto video_decode =

	gst_bin_add_many (GST_BIN (gData.pipeline),
					  gData.rtsp_source,
					  gData.rtsp_depay,
					  gData.h264parse,
					  gData.rtsp_264_decode,
					  gData.video_convert,
					  gData.caps_filter,
					  gData.app_sink,
					  nullptr);

// 	gst_bin_add_many (GST_BIN (gData.pipeline),
// //					  gData.source,
// //					  gData.tee,

// 					  gData.audio_queue,
// 					  gData.audio_convert,
// 					  gData.audio_resample,
// 					  gData.audio_sink,

// //					  gData.video_queue,
// //					  gData.video_convert,
// //					  gData.video_sink,

// 					  gData.video_out_queue,
// 					  gData.video_convert,
// 					  gData.video_sink,
// 					  gData.video_out,
// 					  nullptr);

/*	if (gst_element_link_many(//gData.tee,
							  gData.video_queue,
							  gData.video_convert,
							  gData.video_sink,
							  gData.video_out,
							  nullptr) != TRUE ) {
		g_printerr ("Video elements could not be linked.\n");
		gst_object_unref (gData.pipeline); //return -1;
	}*/

	// if (gst_element_link_many(gData.audio_queue, gData.audio_convert, gData.audio_resample, gData.audio_sink, nullptr) != TRUE ) {
	// 	g_printerr ("Audio elements could not be linked.\n");
	// 	gst_object_unref (gData.pipeline); //return -1;
	// }

	// if (gst_element_link_many(gData.video_out_queue, gData.video_convert, gData.video_sink, gData.video_out, nullptr) != TRUE ) {
	// 	g_printerr ("App elements could not be linked.\n");
	// 	gst_object_unref (gData.pipeline);
	//  }

	if (gst_element_link_many(gData.rtsp_depay,
							  gData.h264parse,
							  gData.rtsp_264_decode,
							  gData.video_convert,
							  gData.app_sink, nullptr) != TRUE) {
		g_printerr ("RTSP elements could not be linked.\n");
	}

//	g_print ("In NULL state:\n");
//	gchar source[] = "src";
//	print_pad_capabilities (gData.video_convert, source);
//	gchar sink[] = "sink";
//	print_pad_capabilities (gData.video_sink, sink);

/*	GstPad* tee_audio_pad = gst_element_request_pad_simple (gData.tee, "src_%u");
	g_print ("Obtained request pad %s for audio branch.\n", gst_pad_get_name (tee_audio_pad));
	GstPad* queue_audio_pad = gst_element_get_static_pad (gData.audio_queue, "sink");

	if (gst_pad_link (tee_audio_pad, queue_audio_pad) != GST_PAD_LINK_OK) {
		g_printerr ("Audio tee could not be linked\n");
	}

	GstPad* tee_video_pad = gst_element_request_pad_simple (gData.tee, "src_%u");
	g_print ("Obtained request pad %s for video branch.\n", gst_pad_get_name (tee_video_pad));
	GstPad* queue_video_pad = gst_element_get_static_pad (gData.video_queue, "sink");

	if (gst_pad_link (tee_video_pad, queue_video_pad) != GST_PAD_LINK_OK) {
		g_printerr ("Video tee could not be linked\n");
	}

	GstPad* tee_app_pad = gst_element_request_pad_simple (gData.tee, "src_%u");
	g_print ("Obtained request pad %s for app branch.\n", gst_pad_get_name (tee_app_pad));
	GstPad* video_out_queue = gst_element_get_static_pad (gData.video_out_queue, "sink");
*/

	// if (/*gst_pad_link (tee_audio_pad, queue_audio_pad) != GST_PAD_LINK_OK ||*/
	// 	 /*gst_pad_link (tee_video_pad, queue_video_pad) != GST_PAD_LINK_OK ||*/
	// 	 gst_pad_link (tee_app_pad, video_out_queue) != GST_PAD_LINK_OK) {
	// 	 g_printerr ("App Tee could not be linked\n");
	// 	 gst_object_unref (gData.pipeline);
	// 	//return -1;
	// }
	// gst_object_unref (queue_audio_pad);
	// gst_object_unref (queue_video_pad);
	// gst_object_unref (tee_app_pad);

//	g_object_set (gData.source, "uri", "rtsp://192.168.144.108/554", NULL);
//	g_object_set (gData.source, "uri", "file:/home/vildstein/Downloads/bb.mp4", nullptr);

	g_object_set (gData.rtsp_source, "location", "rtsp://192.168.144.108/554", NULL);


//	g_object_set (gData.video_sink, "emit-signals", TRUE, "caps", audio_caps, NULL);
//	g_object_set (gData.video_sink, "emit-signals", TRUE, NULL);

	g_object_set (gData.app_sink, "emit-signals", TRUE, NULL);

//	GstCaps* video_caps = nullptr;
//	GstVideoInfo* video_info = nullptr;
//	gst_video_info_to_caps(video_caps);

//	g_object_set (gData.video_out, "emit-signals", TRUE, NULL);
//	g_object_set (gData.video_sink, "emit-signals", TRUE, NULL);
//	g_object_set (gData.video_out, "emit-signals", TRUE, NULL);


//	auto onNewPtr = &GstHolder::onNewVideoData;

//	auto onNewLam = [this] (GstElement* videoSink)->void {
//		onNewVideoData(videoSink);
//	};

	f_display_42 = [this] (GstElement* videoSink)->void {
		onNewVideoData(videoSink);
	};
//	auto ptrPtr = &onNewLam;

//	g_signal_connect (gData.video_sink, "new-sample", G_CALLBACK (&f_display_42), NULL);
//	g_signal_connect (gData.video_sink, "new-sample", G_CALLBACK (onNew), this);
//	g_signal_connect (gData.video_sink, "new-sample", G_CALLBACK (&onNewLam), this);
//	g_signal_connect (gData.video_out, "new-sample", (GCallback) (&GstHolder::onNewVideoData), this);
//	g_signal_connect (gData.video_out, "new-sample", G_CALLBACK (onNew), this);

	g_signal_connect (gData.app_sink, "new-sample", G_CALLBACK (onNew), this);

	gData.bus = gst_element_get_bus(gData.pipeline);
	gst_bus_add_signal_watch (gData.bus);

//	g_signal_connect (gData.source, "pad-added", (GCallback) GstHolder::onPadAdded, &gData);
	g_signal_connect (gData.rtsp_source, "pad-added", (GCallback) GstHolder::onPadAdded, &gData);
	g_signal_connect (G_OBJECT (gData.bus), "message::error", (GCallback) GstHolder::onErrorCallBack, &gData);
	g_signal_connect (G_OBJECT (gData.bus), "message::eos", (GCallback) onEndOfStreamCallBack, &gData);

//	g_signal_connect (G_OBJECT (gData.bus), "message::state-changed", (GCallback)onEos, NULL);
//	g_timeout_add_seconds (1, (GSourceFunc) onEos, NULL);

	gst_element_set_state (gData.pipeline, GST_STATE_READY);

	gst_object_unref (gData.bus);

	lab = new QLabel;
	lab->setMinimumWidth(500);
	lab->setMinimumHeight(500);
	lab->show();



//	g_main_loop_run (gData.main_loop);
//	proccessBinMessges(gData.bus, gData.pipeline);
}

GstHolder::~GstHolder()
{

//	gst_object_unref (bus);
//	gst_element_set_state (data.pipeline, GST_STATE_NULL);
//	gst_object_unref (data.pipeline);

//	gst_element_release_request_pad (data.tee, tee_audio_pad);
//	gst_element_release_request_pad (data.tee, tee_video_pad);
//	gst_element_release_request_pad (data.tee, tee_app_pad);
//	gst_object_unref (tee_audio_pad);
//	gst_object_unref (tee_video_pad);
//	gst_object_unref (tee_app_pad);

	/* Free resources */
//	gst_element_set_state (data.pipeline, GST_STATE_NULL);
//	gst_object_unref (data.pipeline);


	g_main_loop_quit (g_main_loop);

//	gst_element_set_state(gData.pipeline, GST_STATE_PAUSED);
//	gst_element_set_state(gData.pipeline, GST_STATE_READY);

	g_main_loop_unref (g_main_loop);
	gst_object_unref (gData.bus);
//	gst_message_unref (gData.msg);

	gst_element_set_state (gData.pipeline, GST_STATE_NULL);
	gst_object_unref (gData.pipeline);

	//gst_caps_unref (caps);
	gst_object_unref (videOutPad);

	gst_deinit();
//	QApplication::quit();
}

void GstHolder::startPlaying()
{

//	gst_video_overlay_set_window_handle (GST_VIDEO_OVERLAY (gData.video_sink), wid);

	GstStateChangeReturn res = gst_element_set_state(gData.pipeline, GST_STATE_PLAYING);

	// g_print ("In Playing state:\n");
	// gchar source[] = "src";
	// g_print ("For videoconvert:\n");
	// print_pad_capabilities (gData.video_convert, source);
	// gchar sink[] = "sink";
	// g_print ("For autovideosink:\n");
	// print_pad_capabilities (gData.video_sink, sink);
	// g_print ("For appsink:\n");
	// print_pad_capabilities (gData.video_out, sink);
//	g_main_loop_run(gData.main_loop);

//	if (gst_element_link_pads (gData.video_convert, "src", gData.video_sink, "sink") == TRUE) {
//		g_print ("LINKED\n");
//	}

	if (res == GST_STATE_CHANGE_FAILURE) {
//	  gst_element_set_state (pipeline, GST_STATE_NULL);
//	  gst_object_unref (pipeline);
//	  Exit application
//	  QTimer::singleShot(0, QApplication::activeWindow(), SLOT(quit()));
		g_printerr ("Unable to set the pipeline to the playing state.\n");
		return;
	} else {
		//gst_caps_unref (caps);
		//gst_object_unref (pad);

//		GstPad* pad = gst_element_get_static_pad (gData.video_convert, source);
//		if (!pad) {
//		  g_printerr ("Could not retrieve pad '%s'\n", source);
//		  return;
//		} else {
//			gst_pad_query_caps(pad, NULL);
//		}

		//gst_pad_query_caps()
	}

//	QTimer::singleShot(8000, this, [this](){
		g_main_loop_run (gData.main_loop);
//	});
}

// void GstHolder::setId(WId wid)
// {
// 	gst_video_overlay_set_window_handle (GST_VIDEO_OVERLAY (gData.video_sink), wid);
// 	GstStateChangeReturn res = gst_element_set_state(gData.pipeline, GST_STATE_PLAYING);

// 	if (res == GST_STATE_CHANGE_FAILURE) {
// 		g_printerr ("Unable to set the pipeline to the playing state.\n");
// 		return;
// 	}

// 	g_main_loop_run (rtspData.main_loop);
// }


//#include <QFile>
//#include <QBuffer>
void GstHolder::setDD(GstSample* sample)
{
	GstCaps* caps = gst_sample_get_caps(sample);
//	GstStructure* str = gst_caps_get_structure(caps, 0);
//	str->type;

	GstVideoInfo* videoInfo = NULL;
	videoInfo = gst_video_info_new_from_caps(caps);

	int width = GST_VIDEO_INFO_WIDTH(videoInfo);
	int height = GST_VIDEO_INFO_HEIGHT(videoInfo);
	qsizetype stride = GST_VIDEO_INFO_PLANE_STRIDE(videoInfo, 0); // bytesPerLine
	auto deph = GST_VIDEO_INFO_COMP_DEPTH(videoInfo, 0);

//	if (gst_video_info_set_format(videoInfo, GST_VIDEO_FORMAT_RGBx, width, height) == TRUE) {
//		stride = GST_VIDEO_INFO_PLANE_STRIDE(videoInfo, 0);
//		deph = GST_VIDEO_INFO_COMP_DEPTH(videoInfo, 0);
//	}

//	const auto COLORIMETRY = GST_VIDEO_INFO_COLORIMETRY(videoInfo);

//	gst_structure_get_int(str, "width", &width);
//	gst_structure_get_int(str, "height", &height);

	GstBuffer* buffer = NULL;
//	gint num_samples = CHUNK_SIZE / 2;    /* Because each sample is 16 bits */

//	buffer = gst_buffer_new_and_alloc (CHUNK_SIZE);
	buffer =  gst_sample_get_buffer(sample);
	GstMapInfo map;
	gst_video_info_free(videoInfo);

	if (buffer != NULL && gst_buffer_map (buffer, &map, GST_MAP_READ) == TRUE) {
//		gst_buffer_map (buffer, &map, GST_MAP_READ);
//		qInfo() << "setDD";

//		int width = 0;rtspDatartspData
//		int height = 0;
//		gst_structure_get_int(s, "width", &width);
//		gst_structure_get_int(s, "height", &height);

//		gsize size;
//		guint8* data = gst_map_info_get_data(&map, &size);
//		gint16* data = (gint16*)map.data;

		//uchar* data = static_cast<uchar*>(std::aligned_alloc(4, size));

//		auto alignData = [](const unsigned char* data)-> uint16_t {
//			return *reinterpret_cast<const uint16_t *> (data);
//		};

//		auto aligned_data = alignData(map.data);

//		MyAllocator<64> a;
//		uchar* p;
//		if (uchar* p = a.aligned_alloc<uchar>(32)) {
//			p = map.data;
//			qInfo() << "распределяет uchar в " << (void*)p << " (выравнивание по 32 байтам)\n";
//		}

//		qsizetype bitsPerLine = ((qsizetype(icoAttrib.w) * icoAttrib.nbits + 31) / 32) * 4;
//		QImage img(map.data, width, height, 1024, QImage::Format_RGBA8888);
//		QImage img(p, width, height, width * 4, QImage::Format_RGBA8888);
//		QImage img(map.data, width, height, width * 4, QImage::Format_RGBA8888);
//		QImage img(map.data, width, height, QImage::Format_RGBA8888);

//		QImage img(p, 400, 400, width * 4, QImage::Format_RGBA8888);

		//QFileInfo fi(std::move(fileName));
			//auto baseName = fi.baseName();

//		void* buffer = std::aligned_alloc(4, totalSize);
		//out << img;

		//QImage image;

//		if (!img.isNull() == true) {
//			QFile file(QString("/home/vildstein/img.PNG"));
//
//			if (!file.open(QIODevice::WriteOnly)) {
//				qInfo() << "No File";
//				return;
//			}
//			QDataStream out(&file);
//			QByteArray ba;
//			QBuffer buff(&ba);
//			buff.open(QIODevice::WriteOnly);
//			img.save(&buff, "PNG"); // writes image into ba in PNG format
//			out << ba;

//		}

//		void* rawVideoData = map.data;

		//const auto deph = 32; // Change with format


//		auto newData = (uchar*)std::align(32, sizeof(uchar), rawVideoData, sz);

//		QImage(uchar *data, int width, int height, Format format, QImageCleanupFunction cleanupFunction = nullptr, void *cleanupInfo = nullptr);
//		QImage(const uchar *data, int width, int height, Format format, QImageCleanupFunction cleanupFunction = nullptr, void *cleanupInfo = nullptr);
//		QImage(uchar *data, int width, int height, int bytesPerLine, Format format, QImageCleanupFunction cleanupFunction = nullptr, void *cleanupInfo = nullptr);
//		QImage(const uchar *data, int width, int height, int bytesPerLine, Format format, QImageCleanupFunction cleanupFunction = nullptr, void *cleanupInfo = nullptr);
//		QImage img(newData, 400, height, stride, QImage::Format_RGBA8888);

//		auto sz = map.maxsize; //2439272//auto sz = map.maxsize; //2439272
//		auto allignedMem = static_cast<unsigned char*>(std::aligned_alloc(32, sz));

//		void* p{map.data};
//		auto allignedMem = static_cast<unsigned char*>(std::align(32, sz, p, sz));



//		if (allignedMem != nullptr) {
//			auto res = memcpy(allignedMem, map.data, sz);// std::memcpy(dest, source, sizeof dest);

//		}

//		const auto deph = 8; // Change with format

		int min_bytes_per_line = (width * deph + 7) / 8;

		if (stride < min_bytes_per_line) {
			stride = min_bytes_per_line;
		}

//		auto sz = map.maxsize;
//		auto allignedMem = static_cast<unsigned char*>(std::aligned_alloc(32, sz));
		//QImage img(map.data, width, height, stride, QImage::Format_Grayscale8);
//		QImage img(map.data, width, height, stride, QImage::Format_Grayscale8);
		QPixmap temp = QPixmap::fromImage(std::move(QImage(map.data, width, height, stride, QImage::Format_Grayscale8)), Qt::AutoColor);

//		if (!img.isNull() && temp.convertFromImage(img) == true) {
		if (!temp.isNull()) {
			emit frameRady(temp);

			auto sz = lab->size();
			temp = temp.scaled(sz, Qt::KeepAspectRatio);

			lab->setPixmap(temp);
			lab->update();
			qInfo() << "Succes!!!";
		}

		gst_buffer_unmap (buffer, &map);
	}
	/* Create a new empty buffer */


//	if (gst_buffer_map (buffer, &map, GST_MAP_READ)) {
//	   gint16 *raw = (gint16 *) map.data;

	   /* create samples here */

	   /* unmap buffer when done */

//	 }
}

// void GstHolder::proccessBinMessges(GstBus * bus, GstElement* pipeline)
// {
// 	GstMessage* msg_state = nullptr;
// 	GstMessage* msg_error = nullptr;
// 	GstMessage* msg_EOS = nullptr;
// 	gboolean terminate = FALSE;

// 	do {

// 		msg_state = gst_bus_timed_pop_filtered (bus, GST_CLOCK_TIME_NONE, GST_MESSAGE_STATE_CHANGED);
// 		msg_error = gst_bus_timed_pop_filtered (bus, GST_CLOCK_TIME_NONE, GST_MESSAGE_ERROR);
// 		msg_EOS = gst_bus_timed_pop_filtered (bus, GST_CLOCK_TIME_NONE, GST_MESSAGE_EOS);

// 		/* Parse message */
// 		if (msg_state != NULL) {
// 			switch (GST_MESSAGE_TYPE (msg_state)) {
// 			case GST_MESSAGE_STATE_CHANGED:
// 				/* We are only interested iQApplication::quit();n state-changed messages from the pipeline */
// 				if (GST_MESSAGE_SRC (msg_state) == GST_OBJECT (pipeline)) {
// 					GstState old_state, new_state, pending_state;
// 					gst_message_parse_state_changed (msg_state, &old_state, &new_state, &pending_state);
// 					//g_print ("Pipeline state changed from %s to %s:\n", gst_state_get_name (old_state), gst_state_get_name (new_state));

// 				}
// 				break;
// 			default:
// 			/* We should not reach here */
// 				g_printerr ("Unexpected message received.\n");
// 				break;
// 			}GstElement* rtsp_parse{nullptr};
// 			gst_message_unref (msg_state);
// 		}

// 		if (msg_error != NULL) {
// 			GError *err;
// 			gchar *debug_info;

// 			switch (GST_MESSAGE_TYPE (msg_error)) {
// 			case GST_MESSAGE_ERROR:
// 				gst_message_parse_error (msg_error, &err, &debug_info);
// 				g_printerr ("Error received from element %s: %s\n", GST_OBJECT_NAME (msg_error->src), err->message);
// 				g_printerr ("Debugging information: %s\n", debug_info ? debug_info : "none");
// 				g_clear_error (&err);
// 				g_free (debug_info);
// 				gst_object_unref (pipeline);
// 				pipeline = nullptr;
// 				terminate = TRUE;
// 				break;
// 			default:
// 				/* We should not reach here */
// 				g_printerr ("Unexpected message received.\n");
// 				break;
// 			}
// 			gst_message_unref (msg_error);
// 		}

// 		if (msg_EOS != NULL) {
// 			switch (GST_MESSAGE_TYPE (msg_EOS)) {
// 			case GST_MESSAGE_EOS:
// 				g_print ("End-Of-Stream reached.\n");
// 				terminate = TRUE;
// 				break;
// 			default:
// 				/* We should not reach here */
// 				g_printerr ("Unexpected message received.\n");
// 				break;
// 			}
// 			gst_message_unref (msg_EOS);
// 		}

// 	} while (!terminate);

// }

void GstHolder::onPadAdded(GstElement * src, GstPad* new_pad, GstElemetsStruct* data)
{
//	data = (GstElemetsStruct*) data;

	GstPad* sink_pad = nullptr;
	GstPadLinkReturn ret;
	GstCaps* new_pad_caps = nullptr;
	GstStructure* new_pad_struct = nullptr;
	const gchar* new_pad_type = nullptr;

	g_print ("Received new pad '%s' from '%s':\n", GST_PAD_NAME (new_pad), GST_ELEMENT_NAME (src));

	new_pad_caps = gst_pad_get_current_caps (new_pad);
	new_pad_struct = gst_caps_get_structure (new_pad_caps, 0);
	new_pad_type = gst_structure_get_name (new_pad_struct);

	if (g_str_has_prefix(new_pad_type, "video/x-raw")) {

//		sink_pad = gst_element_get_static_pad (data->video_queue, "sink");
//		sink_pad = gst_element_get_static_pad (data->tee, "sink");
//		sink_pad = gst_element_request_pad_simple (data->tee, "sink");
//		sink_pad = gst_element_get_static_pad (data->video_out_queue, "sink");
//		sink_pad = gst_element_get_static_pad (data->video_convert, "sink");

		if (sink_pad == nullptr) {
			g_printerr ("Video elements could not be linked to the source.\n");
			goto exit;
		}
	}

	if (g_str_has_prefix (new_pad_type, "audio/x-raw")) {

		sink_pad = gst_element_get_static_pad (data->audio_queue, "sink");
//		sink_pad = gst_element_get_static_pad (data->tee, "sink");
//		sink_pad = gst_element_request_pad_simple (data->tee, "src_%u");
		if (sink_pad == nullptr) {
			g_printerr ("Audio elements could not be linked to the source.\n");
			goto exit;
		}
	}

	if (g_str_has_prefix (new_pad_type, "application/x-rtp")) {

		sink_pad = gst_element_get_static_pad (data->rtsp_depay, "sink");
		if (sink_pad == nullptr) {
			g_printerr ("Video RTP elements could not be linked to the source.\n");
			goto exit;
		}

	}

	if (gst_pad_is_linked(sink_pad)) {
		g_print ("We are already linked. Ignoring.\n");
		goto exit;
	}

	if (sink_pad != nullptr) {
		ret = gst_pad_link (new_pad, sink_pad);
	}

	if (sink_pad == nullptr || GST_PAD_LINK_FAILED (ret)) {
		g_print ("Type is '%s' but link failed.\n", new_pad_type);
	} else {
		g_print ("Link succeeded (type '%s').\n", new_pad_type);
	}

exit:
	/* Unreference the new pad's caps, if we got them */
	if (new_pad_caps != nullptr) {
		gst_caps_unref (new_pad_caps);
	}

	/* Unreference the sink pad */
	if (sink_pad != nullptr) {
		gst_object_unref (sink_pad);
	}
}

void GstHolder::onErrorCallBack(GstBus* bus, GstMessage* msg, GstElemetsStruct* data)
{
	GError *err;
	gchar *debug_info;

	/* Print error details on the screen */
	gst_message_parse_error (msg, &err, &debug_info);
	g_printerr ("Error received from element %s: %s\n", GST_OBJECT_NAME (msg->src), err->message);
	g_printerr ("Debugging information: %s\n", debug_info ? debug_info : "none");
	g_clear_error (&err);
	g_free (debug_info);

	/* Set the pipeline to READY (which stops playback) */
	gst_element_set_state (data->pipeline, GST_STATE_READY);
	g_main_loop_quit (data->main_loop);

}

void GstHolder::onEndOfStreamCallBack(GstBus* bus, GstMessage* msg, GstElemetsStruct* data)
{
	qInfo() << "EOS";
	gst_element_set_state (data->pipeline, GST_STATE_READY);

	QApplication::quit();

	qApp->quit();


}

void GstHolder::onNewVideoData(GstElement* videoSink)
{
	GstSample* sample = NULL;

//	GstPad *pad = NULL;
//	GstCaps *caps = NULL;
//	pad = gst_element_get_static_pad (videoSink, "sink");
//	caps = gst_pad_get_current_caps (pad);
//	caps = gst_pad_get_current_caps (pad);

	g_signal_emit_by_name (videoSink, "pull-sample", &sample);

	if (sample != NULL) {
		setDD(sample);
	}

}

void GstHolder::func()
{
//	GstSample* sample = gst_app_sink_pull_sample(gData.video_sink);

}
