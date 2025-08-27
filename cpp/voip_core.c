// android/app/src/main/cpp/voip_core.c
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_EVENTS 32
static char* g_events[MAX_EVENTS];
static int g_head = 0;
static int g_tail = 0;

static void push_event(const char* s) {
    if (!s) return;
    if (g_tail - g_head >= MAX_EVENTS) {
        free(g_events[g_head % MAX_EVENTS]);
        g_head++;
    }
    g_events[g_tail % MAX_EVENTS] = strdup(s);
    g_tail++;
}

static char* pop_event() {
    if (g_tail == g_head) return NULL;
    char* p = g_events[g_head % MAX_EVENTS];
    g_events[g_head % MAX_EVENTS] = NULL;
    g_head++;
    return p;
}

/* --- Shim API --- */
int voip_init(const char* cfg_path) {
    push_event("voip: initialized");
    return 0;
}

int voip_register(const char* sip_uri, const char* user, const char* pwd) {
    char buf[256];
    snprintf(buf, sizeof(buf), "voip: register %s", sip_uri ? sip_uri : "null");
    push_event(buf);
    return 0;
}

int voip_call(const char* uri) {
    char buf[256];
    snprintf(buf, sizeof(buf), "voip: call %s", uri ? uri : "null");
    push_event(buf);
    return 1; // fake call id
}

int voip_hangup(int call_id) {
    char buf[128];
    snprintf(buf, sizeof(buf), "voip: hangup %d", call_id);
    push_event(buf);
    return 0;
}

/* poll event: return malloc'd c-string (caller must free) */
char* voip_poll_event() {
    char* p = pop_event();
    if (!p) return NULL;
    return p;
}

void voip_free_string(char* s) {
    if (!s) return;
    free(s);
}

void voip_simulate_incoming(const char* from) {
    char buf[256];
    snprintf(buf, sizeof(buf), "incoming: %s", from ? from : "unknown");
    push_event(buf);
}

#ifdef __cplusplus
}
#endif
