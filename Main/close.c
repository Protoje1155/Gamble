#include "gamble.h"

void clean_close(int err)
{
	if (err < 0)
		exit(1);
	else if (err > 0)
		exit(0);
}
void clean_exit(int err)
{
	if (err == -1 || err == -3)
		printf(ERROR_ARGC);
	if (err == -2)
		printf(ERROR_MALLOC);
	clean_close(err);
}