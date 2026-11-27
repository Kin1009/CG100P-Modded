/* CG100+: the OS's list popup (Tools, Settings...), drawn like the real one.

   Geometry from the Calculate Tools popup on OS 02.20: the screen behind is
   dimmed with a checkerboard; the panel's outline, border and shadow are
   copied pixel for pixel (popup_assets.h); title in the menu font centred
   at y = 45; items in the menu font at x = 67, y = 72 + 25 k; the selected
   item has a black bar (x 31-355, y-4 .. y+21, corners cut) with white text;
   others have a dotted line at y+21; number badges at x 40, y-2. */
#include "os.h"
#include "osfont.h"
#include "popup_assets.h"


#define ITEM0   72
#define PITCH   25
#define TEXT_X  67
#define BADGE_X 40

static void px(int x, int y, uint16_t c)
{
    if((unsigned)(OS_X + x) < DWIDTH && (unsigned)(OS_Y + y) < DHEIGHT)
        gint_vram[DWIDTH * (OS_Y + y) + OS_X + x] = c;
}

static void blit(int x, int y, uint16_t const *src, int w, int h)
{
    for(int r = 0; r < h; r++)
        for(int c = 0; c < w; c++)
            px(x + c, y + r, src[w * r + c]);
}

void popup_dim(void)
{
    /* Content rows only: the status bar stays as it is */
    for(int y = 23; y < OS_H; y++)
        for(int x = 0; x < OS_W; x++)
            if(!((x + y) & 1))
                px(x, y, OS_BLACK);
}

static void draw(char const *title, char const *const *items, int n, int sel, void (*behind)(void))
{
    /* The screen behind the popup (drawn without dupdate), dimmed, then the panel */
    behind();
    popup_dim();
    for(int i = 0; i < POPUP_SPANS; i++)
        for(int x = popup_spans[i][1]; x <= popup_spans[i][2]; x++)
            px(x, popup_spans[i][0], OS_WHITE);
    for(int i = 0; i < POPUP_BORDER; i++)
        px(popup_border[i][0], popup_border[i][1], OS_BLACK);

    int tw = os_text_width(OSF_MENU, title);
    os_text(OS_X + 191 - tw / 2, OS_Y + 45, OSF_MENU, OS_BLACK, title);

    for(int k = 0; k < n && k < 5; k++) {
        int y = ITEM0 + PITCH * k;
        bool s = (k == sel);
        if(s) {
            for(int r = y - 4; r <= y + 21; r++) {
                int x0 = (r == y - 4 || r == y + 21) ? 32 : 31;
                for(int x = x0; x <= 355; x++)
                    px(x, r, OS_BLACK);
            }
        }
        else if(k + 1 != sel) {
            for(int x = 32; x <= 342; x += 2)
                px(x, y + 21, OS_BLACK);
        }
        if(k < 4)
            blit(BADGE_X, y - 2, s ? badges_sel[k] : badges_uns[k], 24, 22);
        os_text(OS_X + TEXT_X, OS_Y + y, OSF_MENU, s ? OS_WHITE : OS_BLACK, items[k]);
    }
    dupdate();
}

int popup_menu(char const *title, char const *const *items, int n, void (*behind)(void))
{
    static int const digit[4] = { K_1, K_2, K_3, K_4 };
    int sel = 0;
    key_wait_release();
    while(1) {
        draw(title, items, n, sel, behind);
        int k = key_wait();
        if(k == K_UP)   sel = (sel + n - 1) % n;
        if(k == K_DOWN) sel = (sel + 1) % n;
        if(k == K_OK || k == K_EXE) break;
        for(int i = 0; i < 4 && i < n; i++)
            if(k == digit[i]) { sel = i; goto done; }
        if(k == K_BACK || k == K_TOOLS) { sel = -1; break; }
    }
done:
    key_wait_release();
    return sel;
}
