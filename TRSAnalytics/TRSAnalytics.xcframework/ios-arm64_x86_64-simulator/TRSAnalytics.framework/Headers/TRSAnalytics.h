//
//  TRSAnalytics.h
//  TRS_SDK
//
//  Created by 824810056 on 2018/1/16.
//  Copyright © 2018年 牟松. All rights reserved.
//  本文件提供了SDK的初始化方法及相关参数设置方法

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/** SDK 生命周期状态。 */
typedef NS_ENUM(NSInteger, TRSAnalyticsSDKState) {
    /** 尚未初始化。 */
    TRSAnalyticsSDKStateUninitialized,
    /** 已保存配置但尚未开始采集。 */
    TRSAnalyticsSDKStateInitialized,
    /** 正在接受事件、入库并上报。 */
    TRSAnalyticsSDKStateCollecting,
    /** 已停止接受新事件，历史缓存仍保留。 */
    TRSAnalyticsSDKStateStopped,
};

/** 统一门面使用的稳定错误码。 */
typedef NS_ENUM(NSInteger, TRSAnalyticsErrorCode) {
    /** 调用成功。 */
    TRSAnalyticsErrorCodeOK,
    /** 重复初始化且应用身份一致。 */
    TRSAnalyticsErrorCodeAlreadyInitialized,
    /** 重复开启采集。 */
    TRSAnalyticsErrorCodeAlreadyCollecting,
    /** SDK尚未初始化。 */
    TRSAnalyticsErrorCodeNotInitialized,
    /** 采集未开启或已停止。 */
    TRSAnalyticsErrorCodeCollectionDisabled,
    /** 参数格式、范围或属性类型不合法。 */
    TRSAnalyticsErrorCodeInvalidArgument,
    /** 必填配置缺失或配置不合法。 */
    TRSAnalyticsErrorCodeInvalidConfiguration,
    /** 已初始化后尝试切换应用身份。 */
    TRSAnalyticsErrorCodeConfigConflict,
    /** 网络失败或仍有待发送数据。 */
    TRSAnalyticsErrorCodeNetwork,
    /** 未分类内部错误。 */
    TRSAnalyticsErrorCodeInternal,
};

/** 请求体兼容编码；生产安全边界仍为 HTTPS。 */
typedef NS_ENUM(NSInteger, TRSAnalyticsPayloadEncoding) {
    /** 不额外编码。 */
    TRSAnalyticsPayloadEncodingNone,
    /** 仅兼容旧后端；Base64 不提供加密能力。 */
    TRSAnalyticsPayloadEncodingBase64Legacy,
};

/** 统一同步调用结果；异步最终状态由 completion 返回。 */
@interface TRSAnalyticsResult : NSObject
/** 调用是否成功。 */
@property (nonatomic, assign, readonly, getter=isSuccess) BOOL success;
/** 稳定错误码。 */
@property (nonatomic, assign, readonly) TRSAnalyticsErrorCode code;
/** 脱敏诊断摘要，业务逻辑不应依赖其文本。 */
@property (nonatomic, copy, readonly) NSString *message;
/** 创建 OK 成功结果。 */
+ (instancetype)success;
/** 创建指定成功码的结果。 */
+ (instancetype)successWithCode:(TRSAnalyticsErrorCode)code;
/** 创建失败结果。 */
+ (instancetype)failureWithCode:(TRSAnalyticsErrorCode)code message:(NSString *)message;
@end

/** SDK配置；initialize会复制该对象，调用方之后修改不会影响当前配置。 */
@interface TRSAnalyticsConfiguration : NSObject <NSCopying>
/** 统计服务地址，生产环境应使用 HTTPS。 */
@property (nonatomic, copy) NSString *serverURL;
/** 应用 AppKey。 */
@property (nonatomic, copy) NSString *appKey;
/** 应用 ID。 */
@property (nonatomic, copy) NSString *appId;
/** 可选分发渠道。 */
@property (nonatomic, copy, nullable) NSString *channel;
/** 可选宿主业务设备 ID，不替换 SDK 内建 wmDeviceId。 */
@property (nonatomic, copy, nullable) NSString *appDeviceId;
/** 批量上报阈值，默认20。 */
@property (nonatomic, assign) NSInteger batchSize;
/** 是否启用调试日志与逐条联调行为；生产环境应关闭。 */
@property (nonatomic, assign) BOOL debugEnabled;
/** 请求体兼容编码；Base64不是加密。 */
@property (nonatomic, assign) TRSAnalyticsPayloadEncoding payloadEncoding;
@end

/** 强类型自定义事件；属性值仅支持字符串、数字和布尔值。 */
@interface TRSAnalyticsEvent : NSObject
/** 非空事件编码。 */
@property (nonatomic, copy) NSString *code;
/** 可选事件属性。 */
@property (nonatomic, copy, nullable) NSDictionary<NSString *, id> *properties;
/** 可选事件时长，单位毫秒且不得小于0。 */
@property (nonatomic, strong, nullable) NSNumber *durationMs;
/** 使用事件编码创建事件。 */
- (instancetype)initWithCode:(NSString *)code;
@end

/** 登录用户模型。 */
@interface TRSAnalyticsUser : NSObject
/** 非空业务用户 ID。 */
@property (nonatomic, copy) NSString *userId;
/** 可选显示名。 */
@property (nonatomic, copy, nullable) NSString *name;
/** 可选用户属性。 */
@property (nonatomic, copy, nullable) NSDictionary<NSString *, id> *properties;
/** 使用业务用户 ID 创建用户。 */
- (instancetype)initWithUserId:(NSString *)userId;
@end

/** flush最终结果与剩余队列数回调。 */
typedef void (^TRSAnalyticsFlushCompletion)(TRSAnalyticsResult *result, NSInteger remainingCount);

/** 网脉统计统一公共门面。 */
@interface TRSAnalytics : NSObject

#pragma mark - Unified API vNext

/** 仅初始化配置，不采集设备标识、不入库、不联网。 */
+ (TRSAnalyticsResult *)initializeWithConfiguration:(TRSAnalyticsConfiguration *)configuration;

/** 用户同意隐私政策后开启采集。重复调用幂等。 */
+ (TRSAnalyticsResult *)startCollect;

/** 停止接受新事件，已缓存数据保留。 */
+ (TRSAnalyticsResult *)stopCollect;

/** 当前是否正在采集。 */
+ (BOOL)isCollectEnabled;
/** 当前生命周期状态。 */
+ (TRSAnalyticsSDKState)sdkState;

/** 记录页面开始；properties可为空。 */
+ (TRSAnalyticsResult *)trackPageStart:(NSString *)pageName
                             properties:(nullable NSDictionary<NSString *, id> *)properties;
/** 记录页面结束并计算页面时长。 */
+ (TRSAnalyticsResult *)trackPageEnd:(NSString *)pageName
                           properties:(nullable NSDictionary<NSString *, id> *)properties;
/** 记录强类型自定义事件；返回值表示是否接受，不代表已发送成功。 */
+ (TRSAnalyticsResult *)trackEvent:(TRSAnalyticsEvent *)event;
/** 记录用户登录。 */
+ (TRSAnalyticsResult *)loginUser:(TRSAnalyticsUser *)user;
/** 修改当前用户信息。 */
+ (TRSAnalyticsResult *)updateUser:(TRSAnalyticsUser *)user;
/** 记录用户登出并清理本地用户快照。 */
+ (TRSAnalyticsResult *)logoutUser;
/** 设置后续事件使用的经纬度；SDK不主动申请定位权限。 */
+ (TRSAnalyticsResult *)setLatitude:(double)latitude longitude:(double)longitude;
/** 登记或替换宿主业务设备ID，不改变内建wmDeviceId。 */
+ (TRSAnalyticsResult *)setAppDeviceId:(NSString *)deviceId oldDeviceId:(nullable NSString *)oldDeviceId;
/** 上报第三方标识关联关系。 */
+ (TRSAnalyticsResult *)setDeviceCorrelation:(NSString *)deviceId
                                  machineCode:(nullable NSString *)machineCode
                                  identifiers:(NSDictionary<NSString *, NSString *> *)identifiers;
/** 开始会话保持，必须与endSessionHold成对。 */
+ (TRSAnalyticsResult *)beginSessionHold;
/** 结束会话保持。 */
+ (TRSAnalyticsResult *)endSessionHold;
/** 立即尝试发送缓存；同步结果表示调度状态，最终状态由completion返回。 */
+ (TRSAnalyticsResult *)flushWithCompletion:(nullable TRSAnalyticsFlushCompletion)completion;
/** 清除事件、用户快照和本地设备ID缓存。 */
+ (TRSAnalyticsResult *)clearLocalData;
/** 释放资源并回到未初始化状态；之后可重新初始化。 */
+ (TRSAnalyticsResult *)shutdown;

/**
 * 初始化网脉组件产品
 * @param appKey   开发者在网脉官网申请的appKey
 * @param appID     开发者在网脉官网申请的appID
 * @param staticURL     网脉统计地址
 * @param deviceID 设备ID
 * @param channel 渠道标识，可设置nil表示"App Store".
 * @param attributes 自定义信息   注* 旧设备标识信息以key/value的形式放到该参数中，key = oldDeviceID，如果key传错，将收集不到
                                  个像设备标识信息以key/value的形式放到该参数中，key = gxDeviceID，如果key传错，将收集不到
 */
+ (void)startWithAppKey:(NSString *)appKey
                  appID:(NSString *)appID
              staticURL:(NSString *)staticURL
               deviceID:(nullable NSString *)deviceID
                channel:(nullable NSString *)channel
             attributes:(nullable NSDictionary *)attributes
    __attribute__((deprecated("Use initializeWithConfiguration: and startCollect")));

/**
 * 仅用于在Flutter项目中SDK初始化晚了未响应应用生命周期通知，手动开启运行上报
 * 默认不需要额外调用本代码
 */
+ (void)flutterDoAnalytics
    __attribute__((deprecated("Use the unified lifecycle API and flushWithCompletion:")));

/** 设置是否在console输出sdk的log信息.
 @param logEnable 默认NO(不输出log); 设置为YES, 输出可供调试参考的log信息. 发布产品时必须设置为NO.
 */
+ (void)setLogEnable:(BOOL)logEnable
    __attribute__((deprecated("Configure debugEnabled on TRSAnalyticsConfiguration")));

/**
 * 设置是否切换到debug模式
 * @param debugEnable  默认NO(非debug模式)；设置为YES在debug模式下数据会逐条发送，并可实时在网脉分析端查看
 */
+ (void)setDebugEnable:(BOOL)debugEnable
    __attribute__((deprecated("Configure debugEnabled on TRSAnalyticsConfiguration")));

/**
 * 设置是否对传输数据内容进行加密, 默认NO(不加密).
 * ⚠️⚠️⚠️ 烦请先与项目上确认网脉后端是否支持加密，否则可能引起上报数据不能正常解析。
 @param encryptEnable 设置为YES,  SDK 会将数据内容做加密处理
 */
+ (void)setEncryptEnable:(BOOL)encryptEnable
    __attribute__((deprecated("Use TRSAnalyticsConfiguration.payloadEncoding")));

/**
 * 设置经纬度信息
 * @param longitude 经度
 * @param latitude 纬度
 */
+ (void)setLongitude:(nullable NSString *)longitude latitude:(nullable NSString *)latitude
    __attribute__((deprecated("Use setLatitude:longitude:")));

/**
 * 获取网脉设备码
 */
+ (NSString *)uuid;

#pragma mark - 数据统计

/**
 * 进入页面调用
 * @param pageName 自定义页面名称
 */
+ (void)pageBegin:(NSString *)pageName
    __attribute__((deprecated("Use trackPageStart:properties:")));

/**
 * 离开页面调用
 * @param pageName 自定义页面名称
 */
+ (void)pageEnd:(NSString *)pageName
    __attribute__((deprecated("Use trackPageEnd:properties:")));

/**
 * 离开页面调用
 * @param pageName 自定义页面名称
 * @param properties 其他页面相关信息 注* 相关字段见文档
 */
+ (void)pageEnd:(NSString *)pageName properties:(nullable NSDictionary *)properties
    __attribute__((deprecated("Use trackPageEnd:properties:")));

/**
 * 事件方法
 * @param eventCode 事件编号
 */
+ (void)event:(NSString *)eventCode
    __attribute__((deprecated("Use trackEvent:")));

/**
 * 事件方法
 * @param eventCode 事件编号
 * @param properties 事件其他相关信息 注* 相关字段见文档
 */
+ (void)event:(NSString *)eventCode properties:(nullable NSDictionary *)properties
    __attribute__((deprecated("Use trackEvent:")));

#pragma mark - 用户相关

/**
 * 登录方法
 * @param info 用户信息  注目前用户模块只支持用户名（se_un）和用户ID（uid）两个字段
 */
+ (void)login:(NSDictionary *)info
    __attribute__((deprecated("Use loginUser:")));

/**
 * 修改用户信息
 * @param info 用户信息  注目前用户模块只支持用户名（se_un）和用户ID（uid）两个字段
 */
+ (void)modifyUserInfo:(NSDictionary *)info
    __attribute__((deprecated("Use updateUser:")));

/**
 * 退出方法
 */
+ (void)logout
    __attribute__((deprecated("Use logoutUser")));

@end

NS_ASSUME_NONNULL_END

