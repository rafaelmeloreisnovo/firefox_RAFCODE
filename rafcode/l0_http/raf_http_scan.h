#ifndef RAF_HTTP_SCAN_H
#define RAF_HTTP_SCAN_H
#if defined(__CHAR_BIT__) && __CHAR_BIT__ != 8
#error "8-bit bytes required"
#endif
_Static_assert(sizeof(unsigned int) == 4, "32-bit unsigned int required");
/* Separately authored, review-only candidate. License grant pending. */
enum raf_http_scan_status {
    RAF_HTTP_BAD_ARGUMENT = -1,
    RAF_HTTP_BAD_FRAMING = -2,
    RAF_HTTP_TOO_LONG = -3,
    RAF_HTTP_NEED_MORE = 0,
    RAF_HTTP_FOUND = 1
};
int raf_http_scan_l0(const unsigned char *bytes, unsigned int length,
                     unsigned int header_limit, unsigned int *end_offset);
/* Caller-owned, single-owner state; initialize before use. Do not deserialize untrusted state. */
struct raf_http_stream {
    unsigned int limit, scanned, phase;
    int status;
};
int raf_http_stream_init(struct raf_http_stream *s, unsigned int limit);
int raf_http_stream_feed(struct raf_http_stream *s, const unsigned char *bytes,
                         unsigned int length, unsigned int *end_offset);
#endif
