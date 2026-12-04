# TRSAnalytics
**TRS网脉移动统计SDK**

**对外集成文档：** [iOS 集成文档](https://my.feishu.cn/wiki/CSKuwozsIifTe8kSdSAcHsBTnRe) · [三端旧 API 迁移指南](https://my.feishu.cn/wiki/GeszwNiTuifZgnk945pcfvZcnqc)

当前发布产物为 **XCFramework**，同时支持真机、Intel Simulator 和 Apple Silicon Simulator。

当前正式版本：**3.0.0**；最低支持 **iOS 12.0**。

CocoaPods 请固定正式标签：

```ruby
pod 'TRSAnalytics', :git => 'https://github.com/trs-mobile/TRSAnalytics.git', :tag => '3.0.0'
```

旧单体 Framework 请使用对应的历史版本标签，不要与新版混合引用。

CocoaPods 集成会将 SDK 隐私清单复制到宿主 App 的 `TRSAnalyticsPrivacy.bundle`。手动链接 XCFramework 时，请在宿主归档中检查 SDK 隐私清单确已随 App 打包；若未自动携带，使用独立资源 Bundle 打包 XCFramework 切片中的 `PrivacyInfo.xcprivacy`，不要覆盖宿主自己的隐私清单。

**更新日志:**

**3.0.0（2026-12-03 正式发布）**
1. 提供三端统一 `TRSAnalytics` 门面与 `initialize + startCollect` 两阶段隐私初始化；
2. 旧 Objective-C API 保持兼容并增加带替代方法的软弃用提示；
3. 发布格式统一为 XCFramework，内含 Privacy Manifest；通过 CocoaPods 集成会将清单打入宿主 App；
4. 最低系统版本提高至 iOS 12.0；
5. CocoaPods 发布 tag 与 Podspec 版本统一为 `3.0.0`。
6. 修复 BFWM-31 同类风险：应用与页面仅累计真实前台时段，系统校时不再改变时长。

**2.2.0 2026.10.16**
1. 新增三端统一 API 与 `initialize + startCollect` 两阶段隐私门控；
2. 保留全部旧 Objective-C API；
3. 增加 ATT/IDFA 授权检查和 Privacy Manifest；
4. 敏感缓存迁移至 Keychain；
5. 发布格式升级为 XCFramework。

**2.1.5 2026.09.24**
1. 登录、登出补报用户行为事件（se_code 为 login / logout），生产模式立即上报。

**2.1.4 2026.01.12**
1. 解决已知的Bug。

**2.1.3 2024.01.03**
1. 优化手动开启数据上报接口命名。

**2.1.2 2024.01.02**
1. 新增手动开启数据上报fluuterDoAnalytics（）接口，用于解决Flutter项目初始化机制不对；
2. 优化上报设备ID方法。

**2.1.1 2023.12.27**
1. 提升数据安全保护，支持对上报传输数据内容加密。

**2.1.0 2023.12.25**
1. 修复初始化SDK方法中deviceID默认未传值时，未上报设备ID;
2. 修复页面内事件操作序号se_no字段问题；
3. 增加5G网络制式类型支持。

**2.0.9 2021.05.27**
1. 修复进入后台挂起，会导致应用被系统关闭，触发冷启动。

**2.0.8 2021.05.19**
1. 修复应用进入后台挂起，会导致宿主应用被系统关闭，触发冷启动；
2. SDK最低要求系统版本为9.0。

**2.0.7 2020.09.14**
1. 增加网脉SDK设备码（江苏新华日报项目需要）

**2.0.6 2020.06.18**
1. 修正离开页面调用偶尔引发的崩溃问题。

**2.0.5  2020.05.28**
1. 修复提交到后端的SDK版本号字段sv不对的Bug；
2. 更新苹果设备机型信息收集至最新；
3. 解决后台carrier数据有不少未知和境外运营商，上传除大陆已识别运营商外的境外运营商名称。

**2.0.4  2020.01.07**
1. 调整SDK最低要求系统版本为8.0。

**2.0.3  2020.01.06**
1. 修复系统获取最顶层视图ViewController类型可能为空，引起的字典构造崩溃问题。

**2.0.2  2019.06.18**
1. 修复页面统计上报数据时，在页面模型数组遍历的同时删除页面对象，导致页面模型指向指针内容被释放，内存指针内容混乱引起的崩溃。

**2.0.1  2019.04.22**
1. 增加页面稿件类型se_newsArticleType字段统计。
