/*!
* \file Label.h
* \brief 2d绘制图片及标注类
* \author 陈攀
* \date 2025.10.01
*/

#ifndef LABEL_H
#define LABEL_H

#include<QLabel>
#include<QWidget>
#include"CentralWinit2D.h"

/// \brief 2d绘制图片及标注类，继承QLabel
///
/// 内部具体的形状的绘制均交由Shape类进行处理，
/// Shape类为形状基类，
/// 具体的绘制则会调用对应形状类的虚函数。

class My::Label:public QLabel{
    Q_OBJECT

private:

    /// \brief 存储当前鼠标的坐标位置
    float cursorX=0;

    /// \brief 存储当前鼠标的坐标位置
    float cursorY=0;

    /// \brief 右下角放大区域图片
    QPixmap magnifierArea;


public:
    /// \brief 默认标注形状颜色
    QColor color;

    /// \brief 默认-1，current表示当前操作的标注形状的索引
    int current=-1;

    /// \brief 中心图片
    QPixmap* pixmap;

    /// \brief 默认标注形状大小
    float size=float(0.01);

    /// \brief 默认放大倍数
    float zoomLevel=1.0;

    /// \brief 最小/最大缩放倍数
    float minZoomLevel=0.1f;
    float maxZoomLevel=10.0f;

    /// \brief 是否开启放大镜
    bool MagniFier=false;

    /// \brief 存放2d中心组件
    CentralWInit2D* manager;
    
    /// \brief 每次移动标注形状的总偏移量
    float XOffsetSum=0;

    /// \brief 每次移动标注形状的总偏移量
    float YOffsetSum=0;

    /// \brief 是否处于平移拖拽状态
    bool isPanning=false;

    /// \brief 记录平移拖拽上一次全局坐标
    QPoint lastPanGlobalPos;

public:
    /// \brief 标注形状列表
    QList<My::Shape2D*> shapes;

    /// \brief 标注状态，默认为noshape
    My::shapeStatus status=My::shapeStatus::NoShape;

    /// \brief 构造函数
    Label(QWidget* parent):QLabel(parent){
        color.setRgb(100,255,0,100);
        setMouseTracking(true);
        pixmap=new QPixmap();
        setAlignment(Qt::AlignCenter);
        magnifierArea.load(":/icons/icons/temp.jpg");
    }

    /// \brief 重写
    // 主要功能：自定义控件绘制事件，用于绘制标注形状
    void paintEvent(QPaintEvent* event);

    // 主要功能：处理鼠标按下事件，用于开始创建标注或拖动标注形状
    void mousePressEvent(QMouseEvent* event);

    // 主要功能：处理鼠标移动事件，用于动态绘制
    void mouseMoveEvent(QMouseEvent* event);

    // 主要功能：处理鼠标释放事件，用于结束标注事件或结束拖动形状
    void mouseReleaseEvent(QMouseEvent* event);

    // 主要功能：处理鼠标滚轮事件，用于图像缩放
    void wheelEvent(QWheelEvent* event);
    ~Label(){
        delete pixmap;
    }

};

#endif // LABEL_H
