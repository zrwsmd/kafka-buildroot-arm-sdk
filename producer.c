#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <inttypes.h>
#include <librdkafka/rdkafka.h>

static volatile sig_atomic_t run = 1;

static void stop_sig(int sig) {
    (void)sig;
    run = 0;
}

static void dr_msg_cb(rd_kafka_t *rk, const rd_kafka_message_t *rkmessage, void *opaque) {
    (void)rk;
    (void)opaque;

    if (rkmessage->err) {
        fprintf(stderr, "delivery failed: %s\n", rd_kafka_err2str(rkmessage->err));
    } else {
        printf("delivered to topic=%s partition=%d offset=%" PRId64 "\n",
               rd_kafka_topic_name(rkmessage->rkt),
               rkmessage->partition,
               rkmessage->offset);
    }
}

int main(int argc, char **argv) {
    char errstr[512];
    const char *brokers = argc > 1 ? argv[1] : "47.129.128.147:9092";
    const char *topic   = argc > 2 ? argv[2] : "test-topic";
    const char *msg     = argc > 3 ? argv[3] : "hello from buildroot arm64";

    signal(SIGINT, stop_sig);
    signal(SIGTERM, stop_sig);

    rd_kafka_conf_t *conf = rd_kafka_conf_new();
    rd_kafka_conf_set_dr_msg_cb(conf, dr_msg_cb);

    if (rd_kafka_conf_set(conf, "bootstrap.servers", brokers, errstr, sizeof(errstr)) != RD_KAFKA_CONF_OK) {
        fprintf(stderr, "set bootstrap.servers failed: %s\n", errstr);
        return 1;
    }

    if (rd_kafka_conf_set(conf, "client.id", "arm64-producer-demo", errstr, sizeof(errstr)) != RD_KAFKA_CONF_OK) {
        fprintf(stderr, "set client.id failed: %s\n", errstr);
        return 1;
    }

    rd_kafka_t *rk = rd_kafka_new(RD_KAFKA_PRODUCER, conf, errstr, sizeof(errstr));
    if (!rk) {
        fprintf(stderr, "rd_kafka_new failed: %s\n", errstr);
        return 1;
    }

    if (rd_kafka_producev(
            rk,
            RD_KAFKA_V_TOPIC(topic),
            RD_KAFKA_V_VALUE((void *)msg, (size_t)strlen(msg)),
            RD_KAFKA_V_MSGFLAGS(RD_KAFKA_MSG_F_COPY),
            RD_KAFKA_V_END) != RD_KAFKA_RESP_ERR_NO_ERROR) {
        fprintf(stderr, "produce failed: %s\n", rd_kafka_err2str(rd_kafka_last_error()));
        rd_kafka_destroy(rk);
        return 1;
    }

    while (run && rd_kafka_outq_len(rk) > 0) {
        rd_kafka_poll(rk, 100);
    }

    if (rd_kafka_flush(rk, 10000) != RD_KAFKA_RESP_ERR_NO_ERROR) {
        fprintf(stderr, "flush timeout\n");
        rd_kafka_destroy(rk);
        return 1;
    }

    rd_kafka_destroy(rk);
    return 0;
}

