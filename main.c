#include <graphics.h>

#define WINDOW_WIDTH 640
#define WINDOW_HEIGHT 480

#define BUS_START_X 100 // centre of the bus in the first frame
#define BUS_Y 200		// bottom of the bus body, also the centre of the wheels
#define BUS_RADIUS 81	// distance from the centre of the bus to its front and back
#define WHEEL_RADIUS 10

#define ROAD_Y (BUS_Y + WHEEL_RADIUS)
#define POST_START_X 50
#define POST_SPACING 100
#define POST_WIDTH 3
#define POST_HEIGHT 12

#define STEP 1			// pixels moved per frame
#define FRAME_DELAY 25	// milliseconds

// The road and posts move left by offset to make the bus look faster.
void drawRoad(int offset)
{
	int x;

	setlinestyle(DASHED_LINE, 0, 1);
	line(-offset, ROAD_Y, WINDOW_WIDTH, ROAD_Y);

	setlinestyle(SOLID_LINE, 0, 1);
	for (x = POST_START_X - offset % POST_SPACING; x < WINDOW_WIDTH; x += POST_SPACING)
		rectangle(x, ROAD_Y - POST_HEIGHT, x + POST_WIDTH, ROAD_Y);
}

void drawWheel(int x, int y)
{
	// filled, so that the posts pass behind the wheel
	setfillstyle(SOLID_FILL, BLACK);
	fillellipse(x, y, WHEEL_RADIUS, WHEEL_RADIUS);
	arc(x, y, 0, 180, WHEEL_RADIUS + 2);
}

void drawBus(int x, int y)
{
	drawWheel(x - 30, y);
	drawWheel(x + 50, y);

	// top and bottom of the body
	line(x - 77, y - 40, x + 76, y - 40);
	line(x - 80, y, x - 42, y);
	line(x - 18, y, x + 38, y);
	line(x + 62, y, x + 80, y);

	// curved front and back
	arc(x, y - 15, 350, 18, BUS_RADIUS);
	arc(x, y - 15, 162, 190, BUS_RADIUS);

	// roof rack
	rectangle(x - 72, y - 45, x + 30, y - 40);

	// passenger window
	rectangle(x - 72, y - 33, x + 40, y - 25);

	// driver's window
	arc(x + 50, y, 10, 90, 17);
	line(x + 50, y - 17, x + 50, y - 33);
	line(x + 50, y - 33, x + 72, y - 33);
	line(x + 72, y - 33, x + 72, y - 3);
	line(x + 72, y - 3, x + 68, y - 3);
}

int main()
{
	int offset;
	int page = 0;

	initwindow(WINDOW_WIDTH, WINDOW_HEIGHT);

	// run until the bus has left the window or a key is pressed
	for (offset = 0; BUS_START_X + offset - BUS_RADIUS < WINDOW_WIDTH && !kbhit(); offset += STEP)
	{
		// draw on the hidden page, then show it, to prevent flicker
		setactivepage(page);
		cleardevice();
		drawRoad(offset);
		drawBus(BUS_START_X + offset, BUS_Y);
		setvisualpage(page);
		page = 1 - page;
		delay(FRAME_DELAY);
	}

	getch();
	closegraph();
	return 0;
}
