#include <random>
#include <filesystem>
#include <opencv2/opencv.hpp>
#include <vector>
class AutoBackendOnnx;

constexpr int INPUT_W = 640;
constexpr int INPUT_H = 640;

struct Detection
{
    cv::Rect bboxes;    // xmin, ymin, w, h
    float confidence;
    int class_id;
};

struct Segmention
{
    cv::Rect bboxes;    // xmin, ymin, w, h
    float confidence;
    int class_id;
    cv::Mat mask;       // 单通道的灰度图
};

struct KeypointConf
{
    int x;
    int y;
    float confidence;
};

struct Pose
{
    cv::Rect bboxes;    // xmin, ymin, w, h
    float confidence;
    int class_id;
    std::vector<KeypointConf> keypointconf; // 17个关键点
};

static const int SKELETON[][2] =
{
    {0, 1}, {0, 2}, {1, 3}, {2, 4}, {1, 2},     // 头
    {5, 7}, {7, 9}, {6, 8}, {8,10}, {5, 6},     // 手
    {11,13},{13,15},{12,14},{14,16},{11,12},    // 腿
    {5, 11},{6,12}, {3, 5}, {4, 6}              // 躯干
};
static const int NUM_SKELETON = sizeof(SKELETON) / sizeof(SKELETON[0]);




class YoloDetection
{
public:

    ~YoloDetection();

    /**
     * @brief 设置参数
     * @param conf [in] 置信度阈值
     * @param iou  [in] IOU阈值(预测框与真实框交集的面积与它们并集的面积之比)
     * @param mask_threshold [in] mask阈值
     * @param conversionCode [in] 图像转换代码(指定颜色空间的转换类型,例如： cv::COLOR_BGR2GRAY : 从 BGR 转换为灰度图)
     */
    void setParameters(float& conf, float& iou, float& mask_threshold, int conversionCode);

    /**
     * @brief 初始化机器学习模型
     * @param path [in] 模型路径
     * @return true:成功 false:失败
     */
    bool initOnnxModel(const std::string& path);

    /**
     * @param imagePath 图像存储路径
     */
    std::vector<Detection> inference(const std::string& imagePath);
    std::vector<Detection> inference(const cv::Mat& image);

    /**
    * @param imagePath 图像存储路径
    * @param detections 检测结果
    * @return 图像上绘制目标检测框
    */
    cv::Mat draw(const std::string& imagePath, std::vector<Detection>& detections);

private:
    AutoBackendOnnx* m_pAutoBackendOnnx{ nullptr };     // 指向机器学习模型指针
    float m_fConf{ 0.45 };                              // 置信度阈值
    float m_fMaskThreshold{ 0.45 };                     // mask阈值
    float m_fIou{ 0.45 };                               // IOU阈值
    int   m_nConversionCode = cv::COLOR_BGR2RGB;        // 图像转换代码
    bool  m_bIsOnnxModelInit{ false };                  // 是否初始化机器学习模型
};

class YoloSegmention
{
public:

    ~YoloSegmention();

    /**
     * @brief 设置参数
     * @param conf [in] 置信度阈值
     * @param iou  [in] IOU阈值(预测框与真实框交集的面积与它们并集的面积之比)
     * @param mask_threshold [in] mask阈值
     * @param conversionCode [in] 图像转换代码(指定颜色空间的转换类型,例如： cv::COLOR_BGR2GRAY : 从 BGR 转换为灰度图)
     */
    void setParameters(float& conf, float& iou, float& mask_threshold, int conversionCode);

    /**
     * @brief 初始化机器学习模型
     * @param path [in] 模型路径
     * @return true:成功 false:失败
     */
    bool initOnnxModel(const std::string& path);

    /**
     * @param imagePath 图像存储路径
     */
    std::vector<Segmention> inference(const std::string& imagePath);
    std::vector<Segmention> inference(const cv::Mat& image);

    /**
    * @param imagePath 图像存储路径
    * @param segmentions 检测结果
    * @return 图像上绘制掩膜图
    */
    cv::Mat draw(const std::string& imagePath, std::vector<Segmention>& segmentions);

private:
    AutoBackendOnnx* m_pAutoBackendOnnx{ nullptr };     // 指向机器学习模型指针
    float m_fConf{ 0.45 };                              // 置信度阈值
    float m_fMaskThreshold{ 0.45 };                     // mask阈值
    float m_fIou{ 0.45 };                               // IOU阈值
    int   m_nConversionCode = cv::COLOR_BGR2RGB;        // 图像转换代码
    bool  m_bIsOnnxModelInit{ false };                  // 是否初始化机器学习模型
};

class YoloPose
{
public:

    ~YoloPose();

    /**
    * @brief 设置参数
    * @param conf [in] 置信度阈值
    * @param iou  [in] IOU阈值(预测框与真实框交集的面积与它们并集的面积之比)
    * @param mask_threshold [in] mask阈值
    * @param conversionCode [in] 图像转换代码(指定颜色空间的转换类型,例如： cv::COLOR_BGR2GRAY : 从 BGR 转换为灰度图)
    */
    void setParameters(float& conf, float& iou, float& mask_threshold, int conversionCode);

    /**
     * @brief 初始化机器学习模型
     * @param path [in] 模型路径
     * @return true:成功 false:失败
     */
    bool initOnnxModel(const std::string& path);

    /**
     * @param imagePath 图像存储路径
     */
    std::vector<Pose> inference(const std::string& imagePath);
    std::vector<Pose> inference(const cv::Mat& image);

    /**
    * @param imagePath 图像存储路径
    * @param poses 检测结果
    * @return 图像上绘制关键点
    */
    cv::Mat draw(const std::string& imagePath, std::vector<Pose>& poses);

private:
    AutoBackendOnnx* m_pAutoBackendOnnx{ nullptr };     // 指向机器学习模型指针
    float m_fConf{ 0.45 };                              // 置信度阈值
    float m_fMaskThreshold{ 0.45 };                     // mask阈值
    float m_fIou{ 0.45 };                               // IOU阈值
    int   m_nConversionCode = cv::COLOR_BGR2RGB;        // 图像转换代码
    bool  m_bIsOnnxModelInit{ false };                  // 是否初始化机器学习模型
};
