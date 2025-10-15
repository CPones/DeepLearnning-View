#include "inference.h"
#include "onnx_model_base.h"
#include "autobackend.h"
#include <filesystem>

/******************************************************************************
                                  目标检测
******************************************************************************/
std::vector<Detection> YoloDetection::inference(const cv::Mat& image)
{
    std::vector<Detection> results;

    if (image.empty())
    {
        std::cout << "image is empty : "<< std::endl;
        return results;
    }

    // 模型推理
    cv::Mat image_clone = image.clone();
    std::vector<YoloResults> raw_results = m_pAutoBackendOnnx->predict_once(image_clone, m_fConf, m_fIou, m_fMaskThreshold, m_nConversionCode);
    if (raw_results.empty())
    {
        return results;
    }

    // 结果保存
    for (int i = 0; i < raw_results.size(); i++)
    {
        Detection detection;
        detection.bboxes = raw_results[i].bbox;
        detection.confidence = raw_results[i].conf;
        detection.class_id = raw_results[i].class_idx;
        results.push_back(detection);
    }
    return results;
}

YoloDetection::~YoloDetection(){
    if(m_pAutoBackendOnnx){
        delete m_pAutoBackendOnnx;
        m_pAutoBackendOnnx = nullptr;
    }
}

std::vector<Detection> YoloDetection::inference(const std::string& imagePath)
{
    std::vector<Detection> results;

    // 读取图像
    if(!std::filesystem::exists(imagePath))
    {
        std::cout << "imagePath is not exist : " << imagePath << std::endl;
        return results;
    }
    cv::Mat image = cv::imread(imagePath);

    if (image.empty())
    {
        std::cout << "image is empty : " << std::endl;
        return results;
    }

    if (image.channels() == 1)
    {
        cv::cvtColor(image, image, cv::COLOR_GRAY2BGR);
    }

    results = inference(image);
    return results;
}

cv::Mat YoloDetection::draw(const std::string& imagePath, std::vector<Detection>& detections)
{
    // 读取图像
    cv::Mat drawImg;
    if (!std::filesystem::exists(imagePath))
    {
        std::cout << "imagePath is not exist : " << imagePath << std::endl;
        return drawImg;
    }
    cv::Mat image = cv::imread(imagePath);
    if (image.empty())
    {
        std::cout << "imagePath can not read : " << imagePath << std::endl;
        return drawImg;
    }
    if (detections.empty())
    {
        std::cout << "std::vector<Detection>& detections is empty" << std::endl;
        return drawImg;
    }

    // 绘制矩形框和置信度
    drawImg = image.clone();
    for (int i = 0; i < detections.size(); i++)
    {
        cv::Rect bbox = detections[i].bboxes;
        std::string text = std::to_string(detections[i].class_id) + "|" + std::to_string(static_cast<int>(detections[i].confidence * 100)) + "%";
        cv::rectangle(drawImg, bbox, cv::Scalar(0, 0, 255), 10);
        cv::putText(drawImg, text, cv::Point(bbox.x, bbox.y), cv::FONT_HERSHEY_SIMPLEX, 3, cv::Scalar(0, 0, 255), 3);
    }

    std::cout << "==============draw detect sucessful!==============" << std::endl;
    return drawImg;
}

bool YoloDetection::initOnnxModel(const std::string& path)
{
    if (!std::filesystem::exists(path))
    {
        std::cout << "onnx path is not exist!  " << path << std::endl;
        m_bIsOnnxModelInit = false;
        return false;
    }

    // 初始化onnx模型
    const std::string& onnx_logid = "yolo_inference";       // onnx模型日志id
    const std::string& onnx_provider = OnnxProviders::CUDA; // onnx模型推理后端
    try
    {
        // 如果模型对应的指针已存在，则先进行释放
        if (nullptr != m_pAutoBackendOnnx)
        {
            delete m_pAutoBackendOnnx;
            m_pAutoBackendOnnx = nullptr;
        }

        // 初始化onnx模型
        m_pAutoBackendOnnx = new AutoBackendOnnx(path.c_str(), onnx_logid.c_str(), onnx_provider.c_str());

    }
    catch (const std::exception& e)
    {
        auto msg = e.what();
        std::cout << msg << std::endl;
        //throw std::runtime_error(msg);
    }

    m_bIsOnnxModelInit = true;
    return true;
}

void YoloDetection::setParameters(float& conf, float& iou, float& mask_threshold, int conversionCode)
{
    m_fConf = conf;
    m_fIou = iou;
    m_fMaskThreshold = mask_threshold;
    m_nConversionCode = conversionCode;
}

/******************************************************************************
                                  图像分割
******************************************************************************/
std::vector<Segmention> YoloSegmention::inference(const cv::Mat& image)
{
    std::vector<Segmention> results;

    if (image.empty())
    {
        std::cout << "image is empty : " << std::endl;
        return results;
    }

    // 模型推理
    cv::Mat image_clone = image.clone();
    std::vector<YoloResults> raw_results = m_pAutoBackendOnnx->predict_once(image_clone, m_fConf, m_fIou, m_fMaskThreshold, m_nConversionCode);
    if (raw_results.empty())
    {
        return results;
    }

    // 结果保存
    for (int i = 0; i < raw_results.size(); i++)
    {
        Segmention detection;
        detection.bboxes = raw_results[i].bbox;
        detection.confidence = raw_results[i].conf;
        detection.class_id = raw_results[i].class_idx;
        detection.mask = raw_results[i].mask;
        results.push_back(detection);
    }
    return results;
}

YoloSegmention::~YoloSegmention(){
    if(m_pAutoBackendOnnx){
        delete m_pAutoBackendOnnx;
        m_pAutoBackendOnnx = nullptr;
    }
}

std::vector<Segmention> YoloSegmention::inference(const std::string& imagePath)
{
    // 读取图像
    std::vector<Segmention> results;

    // 读取图像
    if (!std::filesystem::exists(imagePath))
    {
        std::cout << "imagePath is not exist : " << imagePath << std::endl;
        return results;
    }
    cv::Mat image = cv::imread(imagePath);

    if (image.empty())
    {
        std::cout << "image is empty : " << std::endl;
        return results;
    }

    if (image.channels() == 1)
    {
        cv::cvtColor(image, image, cv::COLOR_GRAY2BGR);
    }

    results = inference(image);
    return results;
}

cv::Mat YoloSegmention::draw(const std::string& imagePath, std::vector<Segmention>& segmentions)
{
    // 读取图像
    cv::Mat drawImg;
    if (!std::filesystem::exists(imagePath))
    {
        std::cout << "imagePath is not exist : " << imagePath << std::endl;
        return drawImg;
    }
    cv::Mat image = cv::imread(imagePath);
    if (image.empty())
    {
        std::cout << "imagePath can not read : " << imagePath << std::endl;
        return drawImg;
    }
    if (segmentions.empty())
    {
        std::cout << "std::vector<Segmention>& segmentions is empty" << std::endl;
        return drawImg;
    }

    // 绘制掩膜图
    cv::Mat maskBIN;   // 单通道二值图
    cv::Mat maskBGR;   // 三通道二值图
    cv::Mat imageBRG = cv::Mat::zeros(image.size(), image.type());  // 全图尺寸的三通道黑白掩膜图
    for (int i = 0; i < segmentions.size(); i++)
    {
        maskBIN = segmentions[i].mask;
        cv::cvtColor(maskBIN, maskBGR, cv::COLOR_GRAY2BGR);
        maskBGR.copyTo(imageBRG(segmentions[i].bboxes));
    }
    cv::Mat maskCOLOR(image.size(), CV_8UC3, cv::Scalar(0, 0, 255));// 全图尺寸的三通道黑红掩膜图
    maskCOLOR = maskCOLOR.mul(imageBRG, 0.8);
    cv::addWeighted(image, 0.5, maskCOLOR, 0.5, 10, drawImg);

    // 绘制矩形框
    for (int i = 0; i < segmentions.size(); i++)
    {
        cv::Rect bbox = segmentions[i].bboxes;
        std::string text = std::to_string(segmentions[i].class_id) + "|" + std::to_string(static_cast<int>(segmentions[i].confidence * 100)) + "%";
        cv::rectangle(drawImg, bbox, cv::Scalar(0, 0, 255), 1);
        cv::putText(drawImg, text, cv::Point(bbox.x, bbox.y), cv::FONT_HERSHEY_SIMPLEX, 1, cv::Scalar(0, 0, 255), 1);
    }

    std::cout << "==============draw segment sucessful!==============" << std::endl;
    return drawImg;
}

bool YoloSegmention::initOnnxModel(const std::string& path)
{
    if (!std::filesystem::exists(path))
    {
        std::cout << "onnx path is not exist!  " << path << std::endl;
        m_bIsOnnxModelInit = false;
        return false;
    }

    // 初始化onnx模型
    const std::string& onnx_logid = "yolo_inference";       // onnx模型日志id
    const std::string& onnx_provider = OnnxProviders::CUDA; // onnx模型推理后端
    try
    {
        // 如果模型对应的指针已存在，则先进行释放
        if (nullptr != m_pAutoBackendOnnx)
        {
            delete m_pAutoBackendOnnx;
            m_pAutoBackendOnnx = nullptr;
        }

        // 初始化onnx模型
        m_pAutoBackendOnnx = new AutoBackendOnnx(path.c_str(), onnx_logid.c_str(), onnx_provider.c_str());

    }
    catch (const std::exception& e)
    {
        auto msg = e.what();
        std::cout << msg << std::endl;
        //throw std::runtime_error(msg);
    }

    m_bIsOnnxModelInit = true;
    return true;
}

void YoloSegmention::setParameters(float& conf, float& iou, float& mask_threshold, int conversionCode)
{
    m_fConf = conf;
    m_fIou = iou;
    m_fMaskThreshold = mask_threshold;
    m_nConversionCode = conversionCode;
}

/******************************************************************************
                                 关键点检测
******************************************************************************/
std::vector<Pose> YoloPose::inference(const cv::Mat& image)
{
    std::vector<Pose> results;

    if (image.empty())
    {
        std::cout << "image is empty : " << std::endl;
        return results;
    }

    // 模型推理
    cv::Mat image_clone = image.clone();
    std::vector<YoloResults> raw_results = m_pAutoBackendOnnx->predict_once(image_clone, m_fConf, m_fIou, m_fMaskThreshold, m_nConversionCode);
    if (raw_results.empty())
    {
        return results;
    }

    // 结果保存
    for (int i = 0; i < raw_results.size(); i++)
    {
        Pose pose;
        pose.bboxes = raw_results[i].bbox;
        pose.confidence = raw_results[i].conf;
        pose.class_id = raw_results[i].class_idx;
        std::vector<float> raw_keypoints = raw_results[i].keypoints;
        if (raw_keypoints.empty() || (raw_keypoints.size() != 51))
        {
            std::cout << "pose nothing" << std::endl;
            return results;
        }
        std::vector<KeypointConf> kpf(17);
        for (int i = 0; i < 17; i++)
        {

            float x = raw_keypoints[i * 3 + 0];
            float y = raw_keypoints[i * 3 + 1];
            float c = raw_keypoints[i * 3 + 2];
            kpf[i].x = static_cast<int>(x);
            kpf[i].y = static_cast<int>(y);
            kpf[i].confidence = static_cast<float>(c);
        }
        pose.keypointconf = kpf;
        results.push_back(pose);
    }
    return results;
}

YoloPose::~YoloPose(){
    if(m_pAutoBackendOnnx){
        delete m_pAutoBackendOnnx;
        m_pAutoBackendOnnx = nullptr;
    }
}

std::vector<Pose> YoloPose::inference(const std::string& imagePath)
{
    // 读取图像
    std::vector<Pose> results;

    // 读取图像
    if (!std::filesystem::exists(imagePath))
    {
        std::cout << "imagePath is not exist : " << imagePath << std::endl;
        return results;
    }
    cv::Mat image = cv::imread(imagePath);

    if (image.empty())
    {
        std::cout << "image is empty : " << std::endl;
        return results;
    }

    if (image.channels() == 1)
    {
        cv::cvtColor(image, image, cv::COLOR_GRAY2BGR);
    }

    results = inference(image);
    return results;
}

cv::Mat YoloPose::draw(const std::string& imagePath, std::vector<Pose>& poses)
{
    // 读取图像
    cv::Mat drawImg;
    if (!std::filesystem::exists(imagePath))
    {
        std::cout << "imagePath is not exist : " << imagePath << std::endl;
        return drawImg;
    }
    cv::Mat image = cv::imread(imagePath);
    if (image.empty())
    {
        std::cout << "imagePath can not read : " << imagePath << std::endl;
        return drawImg;
    }
    if (poses.empty())
    {
        std::cout << "std::vector<Pose>& poses is empty" << std::endl;
        return drawImg;
    }

    drawImg = image.clone();
    for (int i = 0; i < poses.size(); i++)
    {
        // 绘制骨架连线
        std::vector<KeypointConf> keypointconf = poses[i].keypointconf;
        if (keypointconf.empty() || (keypointconf.size() != 17))
        {
            std::cout << "std::vector<Pose>& poses is empty" << std::endl;
            return drawImg;
        }
        for (int i = 0; i < NUM_SKELETON; ++i) {
            int idx1 = SKELETON[i][0];
            int idx2 = SKELETON[i][1];
            if (idx1 < keypointconf.size() && idx2 < keypointconf.size())
            {
                if (keypointconf[idx1].confidence > 0 && keypointconf[idx2].confidence > 0)
                {
                    cv::line(drawImg, cv::Point(keypointconf[idx1].x, keypointconf[idx1].y),
                        cv::Point(keypointconf[idx2].x, keypointconf[idx2].y),
                        cv::Scalar(0, 0, 255), 1);
                }
            }
        }
        // 绘制骨骼点
        for (int i = 0; i < keypointconf.size(); ++i) {
            if (keypointconf[i].confidence > 0) 
            {
                cv::circle(drawImg, cv::Point(keypointconf[i].x, keypointconf[i].y), 3, cv::Scalar(0, 255, 0), -1);
            }
        }
        // 绘制矩形框和置信度
        cv::Rect bbox = poses[i].bboxes;
        std::string text = std::to_string(poses[i].class_id) + "|" + std::to_string(static_cast<int>(poses[i].confidence * 100)) + "%";
        cv::rectangle(drawImg, bbox, cv::Scalar(0, 0, 255), 1);
        cv::putText(drawImg, text, cv::Point(bbox.x, bbox.y), cv::FONT_HERSHEY_SIMPLEX, 1, cv::Scalar(0, 0, 255), 1);
    }

    std::cout << "==============draw pose sucessful!==============" << std::endl;
    return drawImg;
}

bool YoloPose::initOnnxModel(const std::string& path)
{
    if (!std::filesystem::exists(path))
    {
        std::cout << "onnx path is not exist!  " << path << std::endl;
        m_bIsOnnxModelInit = false;
        return false;
    }

    // 初始化onnx模型
    const std::string& onnx_logid = "yolo_inference";       // onnx模型日志id
    const std::string& onnx_provider = OnnxProviders::CUDA;  // onnx模型推理后端
    try
    {
        // 如果模型对应的指针已存在，则先进行释放
        if (nullptr != m_pAutoBackendOnnx)
        {
            delete m_pAutoBackendOnnx;
            m_pAutoBackendOnnx = nullptr;
        }

        // 初始化onnx模型
        m_pAutoBackendOnnx = new AutoBackendOnnx(path.c_str(), onnx_logid.c_str(), onnx_provider.c_str());

    }
    catch (const std::exception& e)
    {
        auto msg = e.what();
        std::cout << msg << std::endl;
        //throw std::runtime_error(msg);
    }

    m_bIsOnnxModelInit = true;
    return true;
}

void YoloPose::setParameters(float& conf, float& iou, float& mask_threshold, int conversionCode)
{
    m_fConf = conf;
    m_fIou = iou;
    m_fMaskThreshold = mask_threshold;
    m_nConversionCode = conversionCode;
}
