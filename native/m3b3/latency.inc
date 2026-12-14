/* latency.inc - LenonART, 2026-12-12 (ps5-mvfg-next, see NOTICE.md): input-to-screen latency of every real frame.
 * Included by loop_label_inline.inc after antilag.inc. Four timestamps per real frame n, kept in a small ring:
 *   in     the game's pad read that fed frame n (antilag.inc's g_al_last_enter_tsc when the hook of n starts)
 *   entry  the game's SetFlip of n (flip_hook)
 *   gpu    the GPU finished n (its label, wait_label)
 *   shown  our flip of real n was queued (present_now); VideoOut then shows it after the flips still pending ahead of
 *          it, so "screen" adds pending x vblank
 * Written as one "latency:" line into ps5-lsfg-run.txt with the counters: averages and maxima since the last line, for
 * frames shown with generated frames and for real-only / direct frames. No effect on timing: CPU reads only. */
#define LAT_RING 16u
static uint64_t g_lat_seq[LAT_RING], g_lat_in[LAT_RING], g_lat_entry[LAT_RING], g_lat_gpu[LAT_RING];

struct lat_acc
{
    uint64_t n, in_entry, entry_gpu, gpu_shown, screen_wait, total, total_max;
};
static lat_acc g_lat_gen = {}, g_lat_real = {};
static uint64_t g_lat_gpu_n = 0, g_lat_in_gpu = 0, g_lat_in_gpu_max = 0; /* every frame, shown by us or by the GPU */

static void lat_on_entry(uint64_t n, uint64_t entry_tsc)
{
    const uint32_t i = (uint32_t)(n % LAT_RING);
    const uint64_t in = __atomic_load_n(&g_al_last_enter_tsc, __ATOMIC_ACQUIRE);
    g_lat_seq[i] = n;
    g_lat_entry[i] = entry_tsc;
    /* a pad read older than 100 ms is not this frame's (menus, a stall): no sample */
    g_lat_in[i] = (in != 0 && in <= entry_tsc && TSC_NS(in, entry_tsc) < 100000000ull) ? in : 0;
    g_lat_gpu[i] = 0;
}

static void lat_on_gpu(uint64_t n, uint64_t gpu_tsc)
{
    const uint32_t i = (uint32_t)(n % LAT_RING);
    if (g_lat_seq[i] != n || g_lat_gpu[i] != 0)
        return;
    g_lat_gpu[i] = gpu_tsc;
    if (g_lat_in[i] != 0 && gpu_tsc >= g_lat_in[i])
    {
        const uint64_t d = TSC_NS(g_lat_in[i], gpu_tsc);
        g_lat_gpu_n++;
        g_lat_in_gpu += d;
        if (d > g_lat_in_gpu_max)
            g_lat_in_gpu_max = d;
    }
}

static void lat_on_shown(uint64_t n, uint64_t shown_tsc, bool with_gen, int64_t pending, uint64_t vblank_ticks)
{
    const uint32_t i = (uint32_t)(n % LAT_RING);
    if (g_lat_seq[i] != n || g_lat_in[i] == 0 || g_lat_gpu[i] == 0 || shown_tsc < g_lat_gpu[i] ||
        g_lat_gpu[i] < g_lat_entry[i])
        return;
    lat_acc &a = with_gen ? g_lat_gen : g_lat_real;
    const uint64_t screen = pending > 0 ? TSC_NS(0, (uint64_t)pending * vblank_ticks) : 0;
    const uint64_t total = TSC_NS(g_lat_in[i], shown_tsc) + screen;
    a.n++;
    a.in_entry += TSC_NS(g_lat_in[i], g_lat_entry[i]);
    a.entry_gpu += TSC_NS(g_lat_entry[i], g_lat_gpu[i]);
    a.gpu_shown += TSC_NS(g_lat_gpu[i], shown_tsc);
    a.screen_wait += screen;
    a.total += total;
    if (total > a.total_max)
        a.total_max = total;
}

static void lat_acc_text(char *out, size_t cap, const char *name, lat_acc &a)
{
    if (!a.n)
    {
        snprintf(out, cap, "%s none", name);
        return;
    }
    snprintf(out, cap, "%s n %llu total %.1f ms (max %.1f) = input->flip %.1f + flip->gpu %.1f + gpu->ours %.1f + queue %.1f",
             name, (unsigned long long)a.n, a.total / 1e6 / a.n, a.total_max / 1e6, a.in_entry / 1e6 / a.n,
             a.entry_gpu / 1e6 / a.n, a.gpu_shown / 1e6 / a.n, a.screen_wait / 1e6 / a.n);
    a = lat_acc{};
}

static void latency_counters_append(void)
{
    char gen[200], real[200];
    lat_acc_text(gen, sizeof(gen), "with generated", g_lat_gen);
    lat_acc_text(real, sizeof(real), "real only", g_lat_real);
    flog("/data/ps5-framegen-logs/ps5-lsfg-run.txt",
         "latency: same-frame %s%s (blocks ahead %llu, without one %llu, gpu copies %llu, cpu fallbacks %llu) | input->gpu done %.1f ms (max %.1f, n %llu) | %s | %s\n",
         g_sf ? "ON" : "off", g_sf ? (g_sf_gpucopy ? " gpu-copy" : " cpu-copy") : "", (unsigned long long)g_sf_prebuilt,
         (unsigned long long)g_sf_noblock, (unsigned long long)g_sf_gpu_blocks, (unsigned long long)g_sf_gpu_fallbacks, g_lat_gpu_n ? g_lat_in_gpu / 1e6 / g_lat_gpu_n : 0.0, g_lat_in_gpu_max / 1e6,
         (unsigned long long)g_lat_gpu_n, gen, real);
    g_lat_gpu_n = g_lat_in_gpu = g_lat_in_gpu_max = 0;
}
