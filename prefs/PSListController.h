#import <UIKit/UIKit.h>
#import <Foundation/Foundation.h>

// 最小化声明：运行时由 Preferences 框架提供，不在编译期链接
@interface PSListController : UIViewController
- (NSArray *)specifiers;
- (void)reloadSpecifiers;
@end

@interface PSSpecifier : NSObject
+ (instancetype)preferenceSpecifierNamed:(NSString *)name
                                 target:(id)target
                                    set:(SEL)set
                                    get:(SEL)get
                                 detail:(Class)detail
                                   cell:(long)cell
                                   edit:(Class)edit;
- (void)setProperty:(id)value forKey:(NSString *)key;
- (id)propertyForKey:(NSString *)key;
@end
