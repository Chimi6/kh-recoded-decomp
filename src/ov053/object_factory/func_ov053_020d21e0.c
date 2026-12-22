typedef struct OverlayObject OverlayObject;
typedef OverlayObject *(*OverlayObjectFactory)(void);
extern OverlayObject *func_ov053_020d2b20(void);
extern void SetOverlayObjectFactory(OverlayObjectFactory factory);
void func_ov053_020d21e0(void)
{
    SetOverlayObjectFactory(func_ov053_020d2b20);
}
