#include "main.c"
#include <fcntl.h>
#include <io.h>

int main(void) {
    DWORD pixels[HUD_W*HUD_H];
    _setmode(_fileno(stdin), _O_BINARY);
    while (fread(pixels,sizeof pixels,1,stdin)==1) {
        int level=0, frames=0;
        if (decode_hud(pixels,&level,&frames)) printf("%d %d\n",level,frames);
        else puts("miss");
    }
    return 0;
}
