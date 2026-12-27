#include <gccore.h>
#include <wiiuse/wpad.h>

#define REMOTE_BUTTON_COUNT 10

static const char *remote_button_names[REMOTE_BUTTON_COUNT] = {
	"A", "B", "1", "2", "PLUS", "MINUS",
	"UP", "DOWN", "LEFT", "RIGHT"
};

static const u32 remote_button_values[REMOTE_BUTTON_COUNT] = {
	WPAD_BUTTON_A,
	WPAD_BUTTON_B,
	WPAD_BUTTON_1,
	WPAD_BUTTON_2,
	WPAD_BUTTON_PLUS,
	WPAD_BUTTON_MINUS,
	WPAD_BUTTON_UP,
	WPAD_BUTTON_DOWN,
	WPAD_BUTTON_LEFT,
	WPAD_BUTTON_RIGHT
};
