/* V101WORK: survey harness. One typed line per stdin line (as Calculate's 2D editor sends it to cas_line,
   e.g. "solve(2logb(5,3x-2)-logb(5,x)=2)"); prints the answer and each Working row:
     Q <line> | A <answer> | C <code> | W <row> ... | N <note>
   Built like the sim (sim.c with its main renamed): tests/v101harness.sh */
#define main sim_main
#include "../sim/sim.c"
#undef main
extern bool os_extras;
int main(int argc, char **argv)
{
    static uint8_t os[12 << 20];
    char const *img = getenv("CG100_OS") ? getenv("CG100_OS") : "os-2.20.bin";
    FILE *f = fopen(img, "rb");
    if(!f) { perror(img); return 1; }
    fread(os, 1, sizeof os, f); fclose(f);
    m2_os = os;
    if(getenv("SIM_DEG")) settings_default_angle = 0; else settings_default_angle = 1;
    calc_load_settings();
    { void rawpack_init(void); rawpack_init(); }
    static char in[1024], t[2048];
    while(fgets(in, sizeof in, stdin)) {
        in[strcspn(in, "\r\n")] = 0;
        if(!in[0] || in[0] == '#') continue;
        if(in[0] == '!') {          /* !E: the parsed tree as text (probing) */
            cas_reset();
            cx a = cas_parse(in + 1);
            t[0] = 0;
            if(a) cas_text(a, t, sizeof t);
            printf("P %s -> %s (err %d)\n", in + 1, t, cas_error);
            continue;
        }
        expr_t *out = m2_new(NULL, 0, false);
        int code = EV_SYNTAX;
        printf("Q %s\n", in);
        bool ok = cas_line(in, out, &code);
        t[0] = 0;
        if(ok && code == EV_OK) m2_to_ascii(out, t, sizeof t);
        printf("C %d %d %s\n", ok, code, ok && code && ev_reason ? ev_reason : "");
        printf("A %s\n", t);
        for(int i = 0; i < cas_work_nrows; i++) { t[0] = 0; if(cas_work_rows && cas_work_rows[i]) m2_to_ascii(cas_work_rows[i], t, sizeof t); printf("W %s\n", t); }
        if(cas_note[0]) printf("N %s\n", cas_note);
        printf("E\n");
        fflush(stdout);
        m2_free(out);
    }
    return 0;
}
