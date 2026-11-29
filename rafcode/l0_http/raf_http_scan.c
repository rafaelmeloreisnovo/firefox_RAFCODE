#include "raf_http_scan.h"
int raf_http_scan_l0(const unsigned char *bytes, unsigned int length,
                     unsigned int header_limit, unsigned int *end_offset) {
    unsigned int i;
    unsigned int state = 0u;
    if (!bytes || !end_offset || header_limit == 0u) return RAF_HTTP_BAD_ARGUMENT;
    for (i = 0u; i < length; ++i) {
        unsigned char ch;
        if (i >= header_limit) return RAF_HTTP_TOO_LONG;
        ch = bytes[i];
        if (ch == 0u) return RAF_HTTP_BAD_FRAMING;
        if (ch == 13u) {
            if (state == 1u || state == 3u) return RAF_HTTP_BAD_FRAMING;
            state = (state == 2u) ? 3u : 1u;
        } else if (ch == 10u) {
            if (state == 1u) state = 2u;
            else if (state == 3u) { *end_offset = i + 1u; return RAF_HTTP_FOUND; }
            else return RAF_HTTP_BAD_FRAMING;
        } else {
            if (state == 1u || state == 3u) return RAF_HTTP_BAD_FRAMING;
            state = 0u;
        }
    }
    return length >= header_limit ? RAF_HTTP_TOO_LONG : RAF_HTTP_NEED_MORE;
}

int raf_http_stream_init(struct raf_http_stream *s, unsigned int limit) {
    if (!s || !limit) return RAF_HTTP_BAD_ARGUMENT;
    s->limit = limit;
    s->scanned = 0u;
    s->phase = 0u;
    s->status = RAF_HTTP_NEED_MORE;
    return s->status;
}

int raf_http_stream_feed(struct raf_http_stream *s, const unsigned char *bytes,
                         unsigned int length, unsigned int *end_offset) {
    unsigned int i;
    if (!s || !bytes || !end_offset || !s->limit || s->scanned > s->limit ||
        s->phase > 3u || (s->status != RAF_HTTP_NEED_MORE && s->status != RAF_HTTP_FOUND &&
        s->status != RAF_HTTP_BAD_FRAMING && s->status != RAF_HTTP_TOO_LONG)) return RAF_HTTP_BAD_ARGUMENT;
    if (s->status == RAF_HTTP_FOUND) {
        if (s->scanned < 4u || s->phase != 3u) return RAF_HTTP_BAD_ARGUMENT;
        *end_offset = s->scanned;
        return s->status;
    }
    if (s->status != RAF_HTTP_NEED_MORE) return s->status;
    for (i = 0u; i < length && s->scanned < s->limit; ++i) {
        unsigned char ch = bytes[i];
        ++s->scanned;
        if (ch == 0u) { s->status = RAF_HTTP_BAD_FRAMING; break; }
        if (ch == 13u) {
            if (s->phase == 1u || s->phase == 3u) { s->status = RAF_HTTP_BAD_FRAMING; break; }
            s->phase = s->phase == 2u ? 3u : 1u;
        } else if (ch == 10u) {
            if (s->phase == 1u) s->phase = 2u;
            else if (s->phase == 3u) { s->status = RAF_HTTP_FOUND; *end_offset = s->scanned; break; }
            else { s->status = RAF_HTTP_BAD_FRAMING; break; }
        } else {
            if (s->phase == 1u || s->phase == 3u) { s->status = RAF_HTTP_BAD_FRAMING; break; }
            s->phase = 0u;
        }
    }
    if (s->status == RAF_HTTP_NEED_MORE && s->scanned == s->limit) s->status = RAF_HTTP_TOO_LONG;
    return s->status;
}
