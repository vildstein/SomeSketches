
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

	gst_bin_add_many (GST_BIN (gData.pipeline),
					  gData.rtsp_source,
					  gData.rtsp_depay,
					  gData.h264parse,
					  gData.rtsp_264_decode,
					  gData.video_convert,
					  gData.caps_filter,
					  gData.app_sink,
					  nullptr);


	if (gst_element_link_many(gData.rtsp_depay,
							  gData.h264parse,
							  gData.rtsp_264_decode,
							  gData.video_convert,
							  gData.caps_filter,
							  gData.app_sink, nullptr) != TRUE) {
		g_printerr ("RTSP elements could not be linked.\n");
	}

	GstCaps* caps = gst_caps_new_simple("video/x-raw", "format", G_TYPE_STRING, "RGB", nullptr);
	g_object_set(gData.caps_filter, "caps", caps, nullptr);
	gst_caps_unref(caps);

	g_object_set (gData.rtsp_source, "location", "rtsp://192.168.144.108/554", NULL);


//	g_object_set (gData.video_sink, "emit-signals", TRUE, "caps", audio_caps, NULL);
//	g_object_set (gData.video_sink, "emit-signals", TRUE, NULL);

	g_object_set (gData.app_sink, "emit-signals", TRUE, NULL);



	f_display_42 = [this] (GstElement* videoSink)->void {
		onNewVideoData(videoSink);
	};

	g_signal_connect (gData.app_sink, "new-sample", G_CALLBACK (onNew), this);

	gData.bus = gst_element_get_bus(gData.pipeline);
	gst_bus_add_signal_watch (gData.bus);

	g_signal_connect (gData.rtsp_source, "pad-added", (GCallback) GstHolder::onPadAdded, &gData);
	g_signal_connect (G_OBJECT (gData.bus), "message::error", (GCallback) GstHolder::onErrorCallBack, &gData);
	g_signal_connect (G_OBJECT (gData.bus), "message::eos", (GCallback) onEndOfStreamCallBack, &gData);


	gst_element_set_state (gData.pipeline, GST_STATE_READY);

	gst_object_unref (gData.bus);

	lab = new QLabel;
	lab->setMinimumWidth(500);
	lab->setMinimumHeight(500);
	lab->show();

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
//	gst_object_unref (videOutPad);

	gst_deinit();
//	QApplication::quit();
}

void GstHolder::startPlaying()
{

//	gst_video_overlay_set_window_handle (GST_VIDEO_OVERLAY (gData.video_sink), wid);

	GstStateChangeReturn res = gst_element_set_state(gData.pipeline, GST_STATE_PLAYING);

	if (res == GST_STATE_CHANGE_FAILURE) {
		g_printerr ("Unable to set the pipeline to the playing state.\n");
		return;
	} else {

	}
	g_main_loop_run (gData.main_loop);
}

void GstHolder::setDD(GstSample* sample)
{
	GstCaps* caps = gst_sample_get_caps(sample);

	GstVideoInfo* videoInfo = NULL;
	videoInfo = gst_video_info_new_from_caps(caps);

	int width = GST_VIDEO_INFO_WIDTH(videoInfo);
	int height = GST_VIDEO_INFO_HEIGHT(videoInfo);
	qsizetype stride = GST_VIDEO_INFO_PLANE_STRIDE(videoInfo, 0); // bytesPerLine
	auto deph = GST_VIDEO_INFO_COMP_DEPTH(videoInfo, 0);

	GstBuffer* buffer = nullptr;
	buffer =  gst_sample_get_buffer(sample);
	GstMapInfo map;
	gst_video_info_free(videoInfo);

	if (buffer != nullptr && gst_buffer_map (buffer, &map, GST_MAP_READ) == TRUE) {


		int min_bytes_per_line = (width * deph + 7) / 8;

		if (stride < min_bytes_per_line) {
			stride = min_bytes_per_line;
		}

		QPixmap temp = QPixmap::fromImage(std::move(QImage(map.data, width, height, stride, QImage::Format_RGB888)), Qt::AutoColor);

//		if (!img.isNull() && temp.convertFromImage(img) == true) {
		if (!temp.isNull()) {
			emit frameRady(temp);

			auto sz = lab->size();
			temp = temp.scaled(sz, Qt::KeepAspectRatio);

			lab->setPixmap(temp);
			lab->update();

		} else {
			qInfo() << "Not Succes!!!";
		}

		gst_buffer_unmap (buffer, &map);
	}

	//	gst_caps_unref(caps);
}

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
