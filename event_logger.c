#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#ifdef _WIN32
  #include <windows.h>
  long long now_ms() { return (long long)GetTickCount64(); }
#else
  #include <time.h>
  long long now_ms() {
      struct timespec ts;
      clock_gettime(CLOCK_MONOTONIC, &ts);
      return (long long)ts.tv_sec * 1000LL + ts.tv_nsec / 1000000LL;
  }
#endif

/* -------------------- 1) Event Types -------------------- */
typedef enum {
    EVT_INIT = 0,
    EVT_SENSOR_READ,
    EVT_LED_TOGGLE,
    EVT_TASK_DONE,
    EVT_WARNING,
    EVT_ERROR
} EventType;

const char* event_type_to_str(EventType t) {
    switch (t) {
        case EVT_INIT:        return "INIT";
        case EVT_SENSOR_READ: return "SENSOR_READ";
        case EVT_LED_TOGGLE:  return "LED_TOGGLE";
        case EVT_TASK_DONE:   return "TASK_DONE";
        case EVT_WARNING:     return "WARNING";
        case EVT_ERROR:       return "ERROR";
        default:              return "UNKNOWN";
    }
}

/* -------------------- 2) Event Struct -------------------- */
typedef struct {
    long long timestamp_ms;     // وقت الحدث
    EventType type;             // نوع الحدث
    int value;                  // قيمة رقمية (مثلاً قراءة حساس / كود خطأ)
    char message[64];           // رسالة قصيرة (اختياري)
} Event;

/* -------------------- 3) Ring Buffer -------------------- */
#define LOG_CAPACITY 50

typedef struct {
    Event buffer[LOG_CAPACITY];
    int head;       // مكان الكتابة القادم
    int count;      // كم حدث مخزّن الآن
    long long start_time_ms;
} EventLogger;

void logger_init(EventLogger *lg) {
    lg->head = 0;
    lg->count = 0;
    lg->start_time_ms = now_ms();
}

/* -------------------- 4) Log API -------------------- */

void log_event(EventLogger *lg, EventType type, int value, const char *msg) {
    Event e;
    e.timestamp_ms = now_ms() - lg->start_time_ms; // زمن نسبي من بداية النظام
    e.type = type;
    e.value = value;

    if (msg) {
        strncpy(e.message, msg, sizeof(e.message) - 1);
        e.message[sizeof(e.message) - 1] = '\0';
    } else {
        e.message[0] = '\0';
    }

    // اكتب في head
    lg->buffer[lg->head] = e;

    // حرّك head دائرياً
    lg->head = (lg->head + 1) % LOG_CAPACITY;

    // لو ما امتلأ بعد، زِد count
    if (lg->count < LOG_CAPACITY)
        lg->count++;
}

/* طباعة آخر الأحداث حسب ترتيبها الصحيح (الأقدم → الأحدث) */
void print_logs(const EventLogger *lg) {
    if (lg->count == 0) {
        printf("No events logged.\n");
        return;
    }

    printf("\n=== EVENT LOGS (%d events) ===\n", lg->count);

    int start_index = (lg->head - lg->count + LOG_CAPACITY) % LOG_CAPACITY;

    for (int i = 0; i < lg->count; i++) {
        int idx = (start_index + i) % LOG_CAPACITY;
        Event e = lg->buffer[idx];

        if (strlen(e.message) > 0) {
            printf("[%6lld ms] %-12s value=%d msg=%s\n",
                   e.timestamp_ms, event_type_to_str(e.type), e.value, e.message);
        } else {
            printf("[%6lld ms] %-12s value=%d\n",
                   e.timestamp_ms, event_type_to_str(e.type), e.value);
        }
    }
    printf("================================\n\n");
}

/* -------------------- 5) Save / Load Binary -------------------- */
/*
Format:
[uint32 count]
repeat count:
  Event struct bytes (fixed size)
*/

bool save_logs(const EventLogger *lg, const char *path) {
    FILE *fp = fopen(path, "wb");
    if (!fp) { perror("fopen"); return false; }

    unsigned int count = (unsigned int)lg->count;
    fwrite(&count, sizeof(count), 1, fp);

    int start_index = (lg->head - lg->count + LOG_CAPACITY) % LOG_CAPACITY;
    for (int i = 0; i < lg->count; i++) {
        int idx = (start_index + i) % LOG_CAPACITY;
        fwrite(&lg->buffer[idx], sizeof(Event), 1, fp);
    }

    fclose(fp);
    return true;
}

bool load_logs(EventLogger *lg, const char *path) {
    FILE *fp = fopen(path, "rb");
    if (!fp) { perror("fopen"); return false; }

    logger_init(lg); // امسح القديم

    unsigned int count = 0;
    if (fread(&count, sizeof(count), 1, fp) != 1) {
        fclose(fp);
        return false;
    }

    for (unsigned int i = 0; i < count; i++) {
        Event e;
        if (fread(&e, sizeof(Event), 1, fp) != 1) {
            fclose(fp);
            return false;
        }

        // نعيد إدخال الأحداث كما هي (مع timestamp الأصلي)
        lg->buffer[lg->head] = e;
        lg->head = (lg->head + 1) % LOG_CAPACITY;
        if (lg->count < LOG_CAPACITY) lg->count++;
    }

    fclose(fp);
    return true;
}

/* -------------------- 6) Demo in main -------------------- */
int main() {
    EventLogger logger;
    logger_init(&logger);

    printf("=== Embedded Event Logger (C) ===\n");

    log_event(&logger, EVT_INIT, 1, "System boot");

    // محاكاة شوية أحداث
    log_event(&logger, EVT_SENSOR_READ, 450, "Temp sensor");
    log_event(&logger, EVT_LED_TOGGLE, 1, "LED ON");
    log_event(&logger, EVT_TASK_DONE, 0, "ReadSensor task done");
    log_event(&logger, EVT_WARNING, 2, "High temp warning");
    log_event(&logger, EVT_ERROR, 3, "Sensor disconnected");

    print_logs(&logger);

    // حفظ
    if (save_logs(&logger, "events.bin"))
        printf("Logs saved to events.bin\n");

    // تجربة تحميل في Logger جديد
    EventLogger logger2;
    if (load_logs(&logger2, "events.bin")) {
        printf("Logs loaded from events.bin\n");
        print_logs(&logger2);
    }

    return 0;
}
