# 对外 CocoaPods 发布仓 Podspec。
Pod::Spec.new do |s|

    s.name         = 'TRSAnalytics'
    s.version      = '3.0.0'
    s.summary      = 'TRS网脉移动统计SDK'
    s.description  = <<-DESC
                  TRS网脉移动统计SDK，用于移动端埋码数据搜集
                   DESC
    s.homepage     = 'https://github.com/trs-mobile/TRSAnalytics'

    s.license      = { :type => 'MIT', :file => 'LICENSE' }

    s.requires_arc = true
    s.platform     = :ios, '12.0'
    s.ios.deployment_target = '12.0'
    s.frameworks   = 'UIKit', 'Foundation', 'CoreTelephony', 'AdSupport', 'AppTrackingTransparency'

    s.author       = { 'wu.jianjun' => 'wu.jianjun@trs.com.cn' }
    s.source       = {
      :git => 'https://github.com/trs-mobile/TRSAnalytics.git',
      :tag => s.version.to_s
    }

    s.vendored_frameworks = 'TRSAnalytics/TRSAnalytics.xcframework'
    # The static XCFramework is linked, not embedded. Copy its shared manifest via a resource bundle.
    s.resource_bundles = {
      'TRSAnalyticsPrivacy' => ['TRSAnalytics/TRSAnalytics.xcframework/ios-arm64/TRSAnalytics.framework/PrivacyInfo.xcprivacy']
    }
    s.pod_target_xcconfig = { 'GENERATE_INFOPLIST_FILE' => 'YES' }
    s.user_target_xcconfig = { 'GENERATE_INFOPLIST_FILE' => 'YES' }

end
