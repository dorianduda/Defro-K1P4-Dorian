#ifndef SCHEDULE_MANAGER_H
#define SCHEDULE_MANAGER_H

#include <Arduino.h>
#include <cstdio>
#include <cstring>

struct ScheduleRule {
    bool enabled = true;
    uint8_t daysMask = 0x7F; // bit 0=Nd, 1=Pn, 2=Wt, 3=Sr, 4=Cz, 5=Pt, 6=Sb
    uint16_t startMin = 0;   // 0..1439
    uint16_t endMin = 0;     // 0..1439 (startMin > endMin => przedział nocny przez północ)
    int8_t tempCO = -1;      // -1 = brak zmiany, lub 40..85 °C
    int8_t tempValve1 = -1;  // -1 = brak zmiany, lub 15..85 °C
    char label[24] = "";
};

class ScheduleManager {
public:
    static const size_t MAX_RULES = 16;
    bool scheduleEnabled = false;
    ScheduleRule rules[MAX_RULES];
    size_t ruleCount = 0;

    static bool isRuleActiveAt(const ScheduleRule &r, int wday, uint16_t minOfDay) {
        if (!r.enabled || wday < 0 || wday > 6 || minOfDay >= 1440) return false;
        if (r.startMin == r.endMin) return false;

        if (r.startMin < r.endMin) {
            if ((r.daysMask & (1U << wday)) == 0) return false;
            return (minOfDay >= r.startMin && minOfDay < r.endMin);
        }

        // Przedział przechodzący przez północ (np. 22:00 - 06:00)
        if (minOfDay >= r.startMin) {
            return (r.daysMask & (1U << wday)) != 0;
        }
        if (minOfDay < r.endMin) {
            int prevDay = (wday + 6) % 7;
            return (r.daysMask & (1U << prevDay)) != 0;
        }
        return false;
    }

    int findActiveRuleIndex(int wday, uint16_t minOfDay) const {
        if (!scheduleEnabled) return -1;
        for (size_t i = 0; i < ruleCount; i++) {
            if (isRuleActiveAt(rules[i], wday, minOfDay)) {
                return (int)i;
            }
        }
        return -1;
    }

    static void sanitizeLabel(const char *src, char *dst, size_t maxLen) {
        if (!dst || maxLen == 0) return;
        size_t j = 0;
        if (src) {
            for (size_t i = 0; src[i] != '\0' && j + 1 < maxLen; i++) {
                char c = src[i];
                if (c == '"' || c == '\\' || c == '\n' || c == '\r' || c == '\t') c = ' ';
                dst[j++] = c;
            }
        }
        dst[j] = '\0';
    }

    String serializeJson() const {
        String json;
        json.reserve(128 + ruleCount * 96);
        json = "{\"enabled\":";
        json += scheduleEnabled ? "true" : "false";
        json += ",\"rules\":[";
        for (size_t i = 0; i < ruleCount; i++) {
            const ScheduleRule &r = rules[i];
            char safeLbl[24];
            sanitizeLabel(r.label, safeLbl, sizeof(safeLbl));
            char item[144];
            snprintf(item, sizeof(item),
                     "%s{\"en\":%s,\"days\":%u,\"start\":%u,\"end\":%u,\"co\":%d,\"v1\":%d,\"lbl\":\"%s\"}",
                     (i == 0) ? "" : ",",
                     r.enabled ? "true" : "false",
                     (unsigned int)r.daysMask,
                     (unsigned int)r.startMin,
                     (unsigned int)r.endMin,
                     (int)r.tempCO,
                     (int)r.tempValve1,
                     safeLbl);
            json += item;
        }
        json += "]}";
        return json;
    }

    bool parseJsonPayload(const String &json) {
        // Akceptuje {"enabled":true/false,"rules":[{...},{...}]}
        size_t len = json.length();
        if (len < 2) return false;
        const char *s = json.c_str();

        const char *enPtr = strstr(s, "\"enabled\"");
        if (enPtr) {
            const char *col = strchr(enPtr, ':');
            if (col) {
                col++;
                while (*col == ' ' || *col == '\t') col++;
                if (strncmp(col, "true", 4) == 0 || *col == '1') scheduleEnabled = true;
                else if (strncmp(col, "false", 5) == 0 || *col == '0') scheduleEnabled = false;
            }
        }

        const char *rulesArr = strstr(s, "\"rules\"");
        if (!rulesArr) return false;
        const char *arrStart = strchr(rulesArr, '[');
        if (!arrStart) return false;

        ScheduleRule parsed[MAX_RULES];
        size_t parsedCount = 0;

        const char *p = arrStart + 1;
        while (*p && parsedCount < MAX_RULES) {
            const char *objStart = strchr(p, '{');
            const char *arrEnd = strchr(p, ']');
            if (!objStart || (arrEnd && objStart > arrEnd)) break;
            const char *objEnd = strchr(objStart, '}');
            if (!objEnd) break;

            ScheduleRule r;
            auto findKeyInObj = [&](const char *key) -> const char* {
                const char *cur = objStart;
                size_t klen = strlen(key);
                while (cur < objEnd) {
                    const char *hit = strstr(cur, key);
                    if (!hit || hit >= objEnd) return nullptr;
                    const char *col = hit + klen;
                    while (col < objEnd && (*col == ' ' || *col == '\t')) col++;
                    if (col < objEnd && *col == ':') {
                        col++;
                        while (col < objEnd && (*col == ' ' || *col == '\t')) col++;
                        return col;
                    }
                    cur = hit + klen;
                }
                return nullptr;
            };

            if (const char *v = findKeyInObj("\"en\"")) {
                r.enabled = (strncmp(v, "true", 4) == 0 || *v == '1');
            }
            if (const char *v = findKeyInObj("\"days\"")) {
                long d = strtol(v, nullptr, 10);
                r.daysMask = (uint8_t)(d & 0x7F);
            }
            if (const char *v = findKeyInObj("\"start\"")) {
                long st = strtol(v, nullptr, 10);
                if (st >= 0 && st < 1440) r.startMin = (uint16_t)st;
            }
            if (const char *v = findKeyInObj("\"end\"")) {
                long en = strtol(v, nullptr, 10);
                if (en >= 0 && en < 1440) r.endMin = (uint16_t)en;
            }
            if (const char *v = findKeyInObj("\"co\"")) {
                long co = strtol(v, nullptr, 10);
                r.tempCO = (co >= 40 && co <= 85) ? (int8_t)co : -1;
            }
            if (const char *v = findKeyInObj("\"v1\"")) {
                long v1 = strtol(v, nullptr, 10);
                r.tempValve1 = (v1 >= 15 && v1 <= 85) ? (int8_t)v1 : -1;
            }
            if (const char *v = findKeyInObj("\"lbl\"")) {
                if (*v == '"') {
                    v++;
                    const char *q2 = strchr(v, '"');
                    if (q2 && q2 < objEnd) {
                        char tmp[24];
                        size_t copyLen = (size_t)(q2 - v);
                        if (copyLen >= sizeof(tmp)) copyLen = sizeof(tmp) - 1;
                        memcpy(tmp, v, copyLen);
                        tmp[copyLen] = '\0';
                        sanitizeLabel(tmp, r.label, sizeof(r.label));
                    }
                }
            }

            if (r.tempCO > 0 || r.tempValve1 > 0) {
                parsed[parsedCount++] = r;
            }
            p = objEnd + 1;
        }

        ruleCount = parsedCount;
        for (size_t i = 0; i < parsedCount; i++) {
            rules[i] = parsed[i];
        }
        return true;
    }
};

#endif // SCHEDULE_MANAGER_H
