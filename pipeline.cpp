#include <gst/gst.h>
#include <csignal>
#include <cstring>

using namespace std;

static volatile sig_atomic_t parar = 0;

static void encerrar(int)
{
    parar = 1;
}

int main(int argc, char* argv[])
{
    gst_init(nullptr, nullptr);

    bool transmissor = argc == 6 && strcmp(argv[1], "transmitir") == 0;
    bool receptor = argc == 3 && strcmp(argv[1], "receber") == 0;

    if (!transmissor && !receptor)
    {
        g_printerr("Uso: %s transmitir IP PORTA BITRATE_ARQUIVO BITRATE_REDE\n", argv[0]);
        g_printerr("     %s receber PORTA\n", argv[0]);
        return 1;
    }

    guint64 porta;
    guint64 bitrateArquivo;
    guint64 bitrateRede;

    if (!g_ascii_string_to_unsigned(argv[transmissor ? 3 : 2], 10, 1, 65535, &porta, nullptr) ||
        (transmissor &&
            (!g_hostname_is_ip_address(argv[2]) ||
                !g_ascii_string_to_unsigned(argv[4], 10, 1, 2048000, &bitrateArquivo, nullptr) ||
                !g_ascii_string_to_unsigned(argv[5], 10, 1, 2048000, &bitrateRede, nullptr))))
    {
        g_printerr("IP, porta ou bitrate invalido.\n");
        return 1;
    }

    gchar* descricao;

    if (transmissor)
    {
        descricao = g_strdup_printf(
            "videotestsrc is-live=true pattern=ball "
            "! video/x-raw,format=I420,width=640,height=360,framerate=25/1 "
            "! tee name=t "
            "t. ! queue ! x264enc tune=zerolatency bitrate=%u "
            "! h264parse ! mp4mux ! filesink location=gravacao.mp4 "
            "t. ! queue ! x264enc tune=zerolatency bitrate=%u key-int-max=25 "
            "! h264parse config-interval=-1 ! mpegtsmux alignment=7 "
            "! udpsink host=\"%s\" port=%u sync=false",
            static_cast<guint>(bitrateArquivo), static_cast<guint>(bitrateRede),
            argv[2], static_cast<guint>(porta));
    }
    else
    {
        descricao = g_strdup_printf(
            "udpsrc port=%u caps=\"video/mpegts,systemstream=true,packetsize=188\" "
            "! tsdemux ! h264parse ! avdec_h264 ! videoconvert ! autovideosink",
            static_cast<guint>(porta));
    }

    GError* erro = nullptr;
    GstElement* pipeline = gst_parse_launch(descricao, &erro);
    g_free(descricao);

    signal(SIGINT, encerrar);
    GstBus* bus = gst_element_get_bus(pipeline);
    int resultado = 0;

    if (gst_element_set_state(pipeline, GST_STATE_PLAYING) == GST_STATE_CHANGE_FAILURE)
    {
        g_printerr("Falha ao iniciar a pipeline.\n");
        resultado = 1;
    }
    else
    {
        g_print("Pressione Ctrl+C para encerrar.\n");
        auto tipos = static_cast<GstMessageType>(GST_MESSAGE_ERROR | GST_MESSAGE_EOS);
        GstMessage* mensagem = nullptr;

        while (!parar && !mensagem)
            mensagem = gst_bus_timed_pop_filtered(bus, 100 * GST_MSECOND, tipos);

        if (!mensagem && transmissor)
        {
            if (gst_element_send_event(pipeline, gst_event_new_eos()))
                mensagem = gst_bus_timed_pop_filtered(bus, 5 * GST_SECOND, tipos);
        }

        if (mensagem)
        {
            if (GST_MESSAGE_TYPE(mensagem) == GST_MESSAGE_ERROR)
            {
                gst_message_parse_error(mensagem, &erro, nullptr);
                g_printerr("%s\n", erro->message);
                g_clear_error(&erro);
                resultado = 1;
            }

            gst_message_unref(mensagem);
        }
    }

    gst_element_set_state(pipeline, GST_STATE_NULL);
    gst_object_unref(bus);
    gst_object_unref(pipeline);
    return resultado;
}