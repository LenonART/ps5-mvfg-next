/* bundled_xml_test.c (LenonART, 2026-12-14, ps5-mvfg-next) - host test of the patch pack built into the payload
 * (bundled_xml.h, patches/make_bundled.py): it is for this game, every entry parses, every line is a type the payload
 * applies, and each Note credits its author. Run: bash native/one/tests/run_bundled_xml_test.sh */
#include "../xml_patches.h"
#include "../bundled_xml.h"

int main(void) {
    static char b[sizeof(UP_BUNDLED_XML)];
    memcpy(b, UP_BUNDLED_XML, sizeof(b));
    const size_t got = sizeof(b) - 1;
    int fails = 0, n = 0;
    if (!xp_title_ok(b, got, "PPSA38500")) {
        printf("FAIL: the pack is not for PPSA38500\n");
        fails++;
    }
    size_t pos = 0;
    struct xp_entry e;
    while (xp_next_entry(b, got, &pos, &e)) {
        n++;
        static struct xp_line l;
        size_t p = e.body;
        char why[XP_WHY_MAX];
        int lines = 0, r;
        while ((r = xp_entry_line(&e, b, &p, &l, why, sizeof(why))) == XP_LINE_OK)
            lines++;
        if (e.bad || e.unsupported || r != XP_LINE_NONE || lines != e.nlines || !lines) {
            printf("FAIL: \"%s\": %d of %d lines (%s%s%s)\n", e.name, lines, e.nlines, e.bad ? "bad " : "",
                   e.unsupported ? "unsupported " : "", e.why);
            fails++;
        }
        if (strncmp(e.note, "Autor: ", 7) != 0) {
            printf("FAIL: \"%s\": its note does not start with the author\n", e.name);
            fails++;
        }
        if (strcmp(e.appver, "01.002.001") != 0) {
            printf("FAIL: \"%s\": made for %s\n", e.name, e.appver);
            fails++;
        }
    }
    if (n != UP_BUNDLED_ENTRIES) {
        printf("FAIL: %d entries parsed, %d in the pack\n", n, UP_BUNDLED_ENTRIES);
        fails++;
    }
    printf("%s (%d entries)\n", fails ? "FAIL" : "PASS", n);
    return fails != 0;
}
