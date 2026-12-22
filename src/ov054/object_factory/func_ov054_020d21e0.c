typedef struct OverlayObject OverlayObject;
typedef OverlayObject *(*OverlayObjectFactory)(void);
extern OverlayObject *func_ov054_020d362c(void);
extern void SetOverlayObjectFactory(OverlayObjectFactory factory);
void func_ov054_020d21e0(void)
{
    SetOverlayObjectFactory(func_ov054_020d362c);
}
