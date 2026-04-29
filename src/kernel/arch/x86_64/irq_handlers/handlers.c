#include "handlers.h"
#include "../pic/pic.h"

void timer(Pushed_Regs* regs) {
    send_eoi(regs->interrupt);
}
