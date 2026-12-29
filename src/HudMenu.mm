#import <UIKit/UIKit.h>
#include "TweakState.hpp"

@interface FFHudMenuController : NSObject
@property (nonatomic, strong) UIButton* toggleBtn;
@property (nonatomic, strong) UIView* panelView;
@end

@implementation FFHudMenuController
- (void)installInWindow:(UIWindow*)win {
    self.toggleBtn = [UIButton buttonWithType:UIButtonTypeSystem];
    self.toggleBtn.frame = CGRectMake(20, 80, 56, 32);
    self.toggleBtn.backgroundColor = [[UIColor blackColor] colorWithAlphaComponent:0.75];
    [self.toggleBtn setTitle:@"HUD" forState:UIControlStateNormal];
    [self.toggleBtn setTitleColor:[UIColor whiteColor] forState:UIControlStateNormal];
    self.toggleBtn.layer.cornerRadius = 8.0;
    [self.toggleBtn addTarget:self action:@selector(onTogglePanel) forControlEvents:UIControlEventTouchUpInside];
    [win addSubview:self.toggleBtn];

    self.panelView = [[UIView alloc] initWithFrame:CGRectMake(20, 120, 230, 268)];
    self.panelView.backgroundColor = [[UIColor blackColor] colorWithAlphaComponent:0.82];
    self.panelView.layer.cornerRadius = 10.0;
    self.panelView.hidden = YES;

    [self addSwitch:@"ESP" y:12 initial:YES action:@selector(onEspChanged:)];
    [self addSwitch:@"Aim Assist" y:50 initial:NO action:@selector(onAimChanged:)];
    [self addSwitch:@"Silent Aim" y:88 initial:NO action:@selector(onSilentAimChanged:)];
    [self addSwitch:@"No Recoil" y:126 initial:NO action:@selector(onRecoilChanged:)];
    [self addSlider:@"Aim FOV" y:166 min:30 max:180 val:120 action:@selector(onFovChanged:)];
    [self addSlider:@"Smooth" y:214 min:1 max:10 val:4 action:@selector(onSmoothChanged:)];

    [win addSubview:self.panelView];
}

- (void)addSwitch:(NSString*)title y:(CGFloat)y initial:(BOOL)val action:(SEL)sel {
    UILabel* lbl = [[UILabel alloc] initWithFrame:CGRectMake(12, y, 130, 30)];
    lbl.text = title;
    lbl.textColor = [UIColor whiteColor];
    lbl.font = [UIFont systemFontOfSize:13 weight:UIFontWeightMedium];
    [self.panelView addSubview:lbl];

    UISwitch* sw = [[UISwitch alloc] initWithFrame:CGRectMake(160, y, 0, 0)];
    sw.on = val;
    [sw addTarget:self action:sel forControlEvents:UIControlEventValueChanged];
    [self.panelView addSubview:sw];
}

- (void)addSlider:(NSString*)title y:(CGFloat)y min:(float)min max:(float)max val:(float)val action:(SEL)sel {
    UILabel* lbl = [[UILabel alloc] initWithFrame:CGRectMake(12, y, 200, 18)];
    lbl.text = title;
    lbl.textColor = [UIColor lightGrayColor];
    lbl.font = [UIFont systemFontOfSize:11];
    [self.panelView addSubview:lbl];

    UISlider* sl = [[UISlider alloc] initWithFrame:CGRectMake(12, y + 18, 206, 24)];
    sl.minimumValue = min;
    sl.maximumValue = max;
    sl.value = val;
    [sl addTarget:self action:sel forControlEvents:UIControlEventValueChanged];
    [self.panelView addSubview:sl];
}

- (void)onTogglePanel { self.panelView.hidden = !self.panelView.hidden; }
- (void)onEspChanged:(UISwitch*)s { g_tweak_state.esp_enabled.store(s.isOn); }
- (void)onAimChanged:(UISwitch*)s { g_tweak_state.aim_enabled.store(s.isOn); }
- (void)onSilentAimChanged:(UISwitch*)s { g_tweak_state.silent_aim_enabled.store(s.isOn); }
- (void)onRecoilChanged:(UISwitch*)s { g_tweak_state.no_recoil_enabled.store(s.isOn); }
- (void)onFovChanged:(UISlider*)s { g_tweak_state.aim_fov_px.store(s.value); }
- (void)onSmoothChanged:(UISlider*)s { g_tweak_state.aim_smooth.store(s.value); }
@end

static FFHudMenuController* g_hud_menu = nil;

extern "C" void ff_install_hud_menu(void) {
    dispatch_async(dispatch_get_main_queue(), ^{
        UIWindow* keyWin = nil;
        for (UIScene* scene in [UIApplication sharedApplication].connectedScenes) {
            if ([scene isKindOfClass:[UIWindowScene class]]) {
                for (UIWindow* w in ((UIWindowScene*)scene).windows) {
                    if (w.isKeyWindow) { keyWin = w; break; }
                }
            }
            if (keyWin) break;
        }
        if (!keyWin || g_hud_menu) return;
        g_hud_menu = [[FFHudMenuController alloc] init];
        [g_hud_menu installInWindow:keyWin];
    });
}
