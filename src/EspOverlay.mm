#import <UIKit/UIKit.h>
#include <cmath>
#include <vector>
#include "OffsetsConfig.hpp"

struct Vec2 { float x, y; };
struct Vec3 { float x, y, z; };
struct Matrix4x4 { float m[16]; }; // Unity column-major
struct EspBox { CGRect rect; float health_ratio; };

static bool world_to_screen(const Vec3& w, const Matrix4x4& vm, CGSize screen, Vec2& out) {
    float cx = w.x * vm.m[0] + w.y * vm.m[4] + w.z * vm.m[8]  + vm.m[12];
    float cy = w.x * vm.m[1] + w.y * vm.m[5] + w.z * vm.m[9]  + vm.m[13];
    float cw = w.x * vm.m[3] + w.y * vm.m[7] + w.z * vm.m[11] + vm.m[15];
    if (cw < 0.001f || !std::isfinite(cw)) return false;

    float nx = cx / cw;
    float ny = cy / cw;
    out.x = static_cast<float>(screen.width  * 0.5) * (1.0f + nx);
    out.y = static_cast<float>(screen.height * 0.5) * (1.0f - ny);
    return std::isfinite(out.x) && std::isfinite(out.y);
}

@interface FFEspOverlayView : UIView
@property (nonatomic, assign) std::vector<EspBox> boxes;
@end

@implementation FFEspOverlayView
- (instancetype)initWithFrame:(CGRect)frame {
    self = [super initWithFrame:frame];
    if (self) {
        self.backgroundColor = [UIColor clearColor];
        self.userInteractionEnabled = NO;
        self.opaque = NO;
    }
    return self;
}

- (void)drawRect:(CGRect)rect {
    CGContextRef ctx = UIGraphicsGetCurrentContext();
    if (!ctx) return;
    CGContextSetLineWidth(ctx, 1.5);

    for (const auto& b : _boxes) {
        if (CGRectIsInfinite(b.rect) || CGRectIsNull(b.rect)) continue;
        CGContextSetStrokeColorWithColor(ctx, [UIColor redColor].CGColor);
        CGContextStrokeRect(ctx, b.rect);

        CGRect hpBar = CGRectMake(b.rect.origin.x - 5.0, b.rect.origin.y, 3.0, b.rect.size.height * b.health_ratio);
        CGContextSetFillColorWithColor(ctx, [UIColor greenColor].CGColor);
        CGContextFillRect(ctx, hpBar);
    }
}
@end

static FFEspOverlayView* g_overlay = nil;

extern "C" void ff_install_overlay(void) {
    dispatch_async(dispatch_get_main_queue(), ^{
        UIWindow* keyWin = nil;
        for (UIScene* scene in [UIApplication sharedApplication].connectedScenes) {
            if ([scene isKindOfClass:[UIWindowScene class]]) {
                UIWindowScene* ws = (UIWindowScene*)scene;
                for (UIWindow* w in ws.windows) {
                    if (w.isKeyWindow) { keyWin = w; break; }
                }
            }
            if (keyWin) break;
        }
        if (!keyWin || g_overlay) return;

        g_overlay = [[FFEspOverlayView alloc] initWithFrame:keyWin.bounds];
        g_overlay.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
        [keyWin addSubview:g_overlay];
    });
}
