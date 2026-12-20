typedef unsigned char u8;

typedef unsigned short u16;

typedef signed char s8;

typedef short s16;

typedef struct MenuTouchPosition {
    int x;
    int y;
} MenuTouchPosition;

typedef struct MenuTouchPoint {
    u16 x;
    u16 y;
    u8 pad_04[4];
} MenuTouchPoint;

typedef void (*MenuTouchCallback)(int event, MenuTouchPosition *position, int arg);

typedef struct MenuTouchState {
    MenuTouchCallback callback;
    u8 wasTouching : 1;
    u8 touching : 1;
    u8 pressed : 1;
    u8 released : 1;
    u8 dragged : 1;
    u8 pad_04_b5 : 3;
    u8 pad_05;
    MenuTouchPoint points[3];
    s16 current;
    s16 startX;
    s16 startY;
    s16 x;
    s16 y;
    s16 prevX;
    s16 prevY;
} MenuTouchState;

extern MenuTouchState *gMenuCursorState_0206c46c;
extern s8 gMenuCursorNextPoint_0206c434[4];

void GetMenuCursorDelta_02066ad0(MenuTouchPosition *out)
{
    MenuTouchState *state = gMenuCursorState_0206c46c;
    int current = state->current;
    int previous = gMenuCursorNextPoint_0206c434[current];
    MenuTouchPosition delta;

    delta.x = state->points[current].x;
    delta.y = state->points[current].y;
    delta.x -= state->points[previous].x;
    delta.y -= state->points[previous].y;
    *out = delta;
}
