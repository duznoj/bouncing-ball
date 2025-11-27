#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif



#include <stdio.h>
#include <string.h>


#ifdef _WIN32
	#include <windows.h>
#else
	#define _POSIX_C_SOURCE 200809L
	#include <time.h>
#endif

void sleep_ms(int ms) {
#ifdef _WIN32
	Sleep(ms);
#else
	struct timespec ts;
	ts.tv_sec = ms / 1000;
	ts.tv_nsec = (ms % 1000) * 1000000;
	nanosleep(&ts, NULL);
#endif
}


#define WIDTH 128
#define HEIGHT 64
#define RADIUS (10)

static char display[WIDTH * HEIGHT];
static char *table = " _^C";
typedef enum
{
	EMPTY = 0,
	FILL = 1
} Pixel_Type;

void fill(char p)
{
	memset(display, p, sizeof(display));
}

void show()
{
	static char row[WIDTH];
	for(int y = 0; y < HEIGHT; y += 2)
	{
		for(int x = 0; x < WIDTH; x++)
		{
			Pixel_Type top = display[y*WIDTH + x];
			Pixel_Type bottom = display[(y+1)*WIDTH + x];
			row[x] = table[top*2 + bottom];
		}
		fwrite(row, WIDTH, 1, stdout);
		fputc('\n', stdout);
	}
}

void circle(int cx, int cy, int radius)
{
	int x0 = cx - radius;
	int x1 = cx + radius;

	int y0 = cy - radius;
	int y1 = cy + radius;

	for(int y = y0; y <= y1; y++)
	{
		if(0 <= y && y < HEIGHT)
		{
			for(int x = x0; x <= x1; x++)
			{
				if(0 <= x && x < WIDTH)
				{
					int dx = cx - x;
					int dy = cy - y;
					if(dx*dx + dy*dy <= radius*radius)
						display[y*WIDTH + x] = FILL;
				}
			}
		}
	}
}

void clear_screen()
{
	printf("\x1B[H\x1B[0J");
}

#define FPS 15
#define DT (1.0f/FPS)


int main()
{
	int pos_x = 0;
	int pos_y = 0;

	float vel_x = 0;
	float vel_y = 0;

	float gravity_x = 5;
	float gravity_y = 100;

	while(1)
	{
		clear_screen();

		vel_x = vel_x + (gravity_x * DT);
		vel_y = vel_y + (gravity_y * DT);

		pos_x = pos_x + vel_x;
		pos_y = pos_y + vel_y;

		if(pos_y >= HEIGHT - RADIUS)
		{
			pos_y = HEIGHT - RADIUS;
			vel_y *= -0.9;
		}

		if(pos_x >= 2 * WIDTH)
		{
			pos_x = 0;
			pos_y = 0;

			vel_x = 0;
			vel_y = 0;
		}

		fill(EMPTY);
		circle(pos_x, pos_y, RADIUS);
		show();

		sleep_ms(66); //
	}
	return 0;
}
