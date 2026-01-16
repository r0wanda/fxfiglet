#include <stdio.h>
#include <libimg.h>
#include <gint/display.h>
#include <gint/keyboard.h>
#include "utils.h"
#include "fig.h"

extern img_t const font;

int main(void)
{
	dclear(C_WHITE);
	dupdate();
	const struct Figlet fig = parseFont(font);

	getkey();
	return 1;
}
