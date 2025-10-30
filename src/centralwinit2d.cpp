/*!
* \file centralwinit2D.cpp
* \brief 2d中心组件类
* \author 陈攀
* \date 2025.10.01
*/

#include<QJsonDocument>
#include<QJsonParseError>
#include<QColor>
#include<QPainter>
#include<QInputDialog>
#include<QKeyEvent>
#include<QColorDialog>
#include<QCursor>
#include<QFile>
#include<QFileInfo>
#include<QTextStream>
#include<math.h>
#include"mainwindow.h"
#include"Shape2D.h"
#include"Parse.h"
#include"Label.h"
#include"Command2D.h"
#include"CentralWInit2D.h"
#include"inference.h"
#include<opencv2/imgcodecs.hpp>
#include<opencv2/imgproc.hpp>


/// \brief 2d中心组件构造函数
CentralWInit2D::CentralWInit2D(QWidget* w):My::CentralWidget (w){
    
    //初始化command
    command=new My::Command2D();
    command->manager=this;
    
    //初始化中心滚动区域
    sarea=new QScrollArea();
    
    //初始化label
    label=new My::Label(sarea);
    label->manager=this;
}

/// \brief 2d中心组件初始化函数
void CentralWInit2D::setUp(QMainWindow *w){
    w->setCentralWidget(sarea);
    sarea->setWidget(label);
    sarea->setAlignment(Qt::AlignCenter);//居中显示
}

/// \brief 2d中心组件的解析函数
///
/// 在2d模式下，有文件读入时，会调用解析函数，初始化label中的图片以及标注等信息
void CentralWInit2D::parse(const QString &fileName,const QString &labelfileName){
    label->status=My::NoShape;//初始为noshape状态
    label->current=-1;//当前标注初始为-1，即不存在
    
    //加载图片
    //label->pixmap->load(fileName);

	// 加载图片并执行YOLO推理，更新为推理后结果图
	{
		MainWindow* mw=qobject_cast<MainWindow*>(this->parent());
		float conf_threshold = 0.45f;            // 置信度阈值
		float iou_threshold  = 0.45f;            // 非极大值抑制阈值
		float mask_threshold = 0.45f;            // 图像分割阈值
		int conversionCode = cv::COLOR_BGR2RGB;  // 色彩通道转化

		cv::Mat outImg;
		const std::string imgPath = fileName.toStdString();

        if(mw && mw->onnxMode==0){
            // 若用户选择了绝对/相对路径，则按所选；否则尝试默认相对路径 ./onnxFile/yolov11n-det.onnx
            QString detPathQ = mw->onnxPathDet.isEmpty() ? QString("./onnxFile/yolov11n-det.onnx") : mw->onnxPathDet;
            detPathQ = mw->resolveSafeOnnxPath(detPathQ);
            if(!detPathQ.isEmpty()){
                auto detection = new YoloDetection;
                if (detection->initOnnxModel(detPathQ.toStdString())) {
                    detection->setParameters(conf_threshold, iou_threshold, mask_threshold, conversionCode);
                    auto det = detection->inference(imgPath);
                    //outImg = detection->draw(imgPath, det);

                    // 保存为 YOLO txt（cx, cy, w, h 相对归一化）
                    if(!det.empty()){
                        cv::Mat orig = cv::imread(imgPath, cv::IMREAD_COLOR);
                        if(!orig.empty()){
                            const int W = orig.cols;
                            const int H = orig.rows;
                            QFileInfo fi(QString::fromStdString(imgPath));
                            QString txtPath = fi.absoluteDir().absolutePath()+"/"+fi.baseName()+".txt";
                            QString classesPath = fi.absoluteDir().absolutePath()+"/classes.txt";
                            QFile f(txtPath);
                            if(f.open(QIODevice::WriteOnly | QIODevice::Truncate)){
                                QTextStream ts(&f);
                                ts.setRealNumberNotation(QTextStream::FixedNotation);
                                ts.setRealNumberPrecision(6);
                                int maxClassId = -1;
                                for(const auto& d : det){
                                    double x = static_cast<double>(d.bboxes.x);
                                    double y = static_cast<double>(d.bboxes.y);
                                    double w = static_cast<double>(d.bboxes.width);
                                    double h = static_cast<double>(d.bboxes.height);
                                    if(W>0 && H>0 && w>0 && h>0){
                                        double cx = (x + w/2.0) / static_cast<double>(W);
                                        double cy = (y + h/2.0) / static_cast<double>(H);
                                        double ww = w / static_cast<double>(W);
                                        double hh = h / static_cast<double>(H);
                                        int cls = d.class_id;
                                        if(cls > maxClassId) maxClassId = cls;
                                        ts << cls << " " << cx << " " << cy << " " << ww << " " << hh << "\n";
                                    }
                                }
                                f.close();

                                // 生成/更新 classes.txt：按索引顺序一行一个类别名
                                // 若已存在，保留已有名称，只补足缺失索引；默认占位名为 "class_{i}"
                                QStringList lines;
                                if(QFile::exists(classesPath)){
                                    QFile cfIn(classesPath);
                                    if(cfIn.open(QIODevice::ReadOnly)){
                                        QTextStream in(&cfIn);
                                        while(!in.atEnd()){
                                            lines << in.readLine().trimmed();
                                        }
                                        cfIn.close();
                                    }
                                }
                                int needSize = maxClassId + 1;
                                if(needSize > 0){
                                    while(lines.size() < needSize){
                                        lines << QString("class_%1").arg(lines.size());
                                    }
                                    QFile cfOut(classesPath);
                                    if(cfOut.open(QIODevice::WriteOnly | QIODevice::Truncate)){
                                        QTextStream out(&cfOut);
                                        for(int i=0;i<lines.size();++i){
                                            out << lines[i] << "\n";
                                        }
                                        cfOut.close();
                                    }
                                }
                            }
                        }
                    } else {
                        // 检测无目标，将图片加入nodet.csv（绝对路径,文件名, 一行一个，避免重复）
                        QFileInfo fi(QString::fromStdString(imgPath));
                        QString csvPath = fi.absoluteDir().absolutePath()+"/nodet.csv";
                        QString absImg = fi.absoluteFilePath();
                        QString baseName = fi.fileName();
                        QString line = absImg + "," + baseName;
                        bool alreadyExists = false;
                        // 判断是否已存在（避免重复）
                        if(QFile::exists(csvPath)){
                            QFile cfIn(csvPath);
                            if(cfIn.open(QIODevice::ReadOnly)){
                                QTextStream in(&cfIn);
                                while(!in.atEnd()){
                                    if(in.readLine().trimmed() == line){
                                        alreadyExists = true; break;
                                    }
                                }
                                cfIn.close();
                            }
                        }
                        if(!alreadyExists){
                            QFile cfOut(csvPath);
                            if(cfOut.open(QIODevice::Append | QIODevice::Text)){
                                QTextStream out(&cfOut);
                                out << line << "\n";
                                cfOut.close();
                            }
                        }
                    }
                    
                    // 发出检测结果信号：有目标返回true，无目标返回false
                    bool hasTargets = !det.empty();
                    emit mw->detectionResult(QString::fromStdString(imgPath), hasTargets);
                }
                delete detection;
            }
        }
        else if(mw && mw->onnxMode==1){
            QString segPathQ = mw->onnxPathSeg.isEmpty() ? QString("./onnxFile/yolov11n-seg.onnx") : mw->onnxPathSeg;
            segPathQ = mw->resolveSafeOnnxPath(segPathQ);
            if(!segPathQ.isEmpty()){
                auto segmention = new YoloSegmention;
                if (segmention->initOnnxModel(segPathQ.toStdString())) {
                    segmention->setParameters(conf_threshold, iou_threshold, mask_threshold, conversionCode);
                    auto seg = segmention->inference(imgPath);
                    outImg = segmention->draw(imgPath, seg);
                    
                    // 发出检测结果信号：有目标返回true，无目标返回false
                    bool hasTargets = !seg.empty();
                    emit mw->detectionResult(QString::fromStdString(imgPath), hasTargets);
                }
                delete segmention;
            }
        }
        else if(mw && mw->onnxMode==2){
            QString posePathQ = mw->onnxPathPose.isEmpty() ? QString("./onnxFile/yolov11n-pose.onnx") : mw->onnxPathPose;
            posePathQ = mw->resolveSafeOnnxPath(posePathQ);
            if(!posePathQ.isEmpty()){
                auto pose = new YoloPose;
                if (pose->initOnnxModel(posePathQ.toStdString())) {
                    pose->setParameters(conf_threshold, iou_threshold, mask_threshold, conversionCode);
                    auto pr = pose->inference(imgPath);
                    outImg = pose->draw(imgPath, pr);
                    
                    // 发出检测结果信号：有目标返回true，无目标返回false
                    bool hasTargets = !pr.empty();
                    emit mw->detectionResult(QString::fromStdString(imgPath), hasTargets);
                }
                delete pose;
            }
        }

		if (!outImg.empty()) {
			cv::Mat rgbImg;
			cv::cvtColor(outImg, rgbImg, cv::COLOR_BGR2RGB);
			QImage qimg(rgbImg.data, rgbImg.cols, rgbImg.rows, static_cast<int>(rgbImg.step), QImage::Format_RGB888);
			*(label->pixmap) = QPixmap::fromImage(qimg.copy());
		}
		else{
			label->pixmap->load(fileName);
		}
	}
    
    //调用Parse的静态解析函数，初始化标注形状
    My::Parse::parse(fileName,label->shapes,labelfileName);
    
    //清空trashshape
    trashshapes.clear();

    //更新label
    label->update();
      
    //发送解析完毕信号，初始化标签列表
    QList<My::Shape*> temp;
    for(int i=0;i<label->shapes.length();i++){
        temp.push_back(label->shapes[i]);
    }

    emit labelsFinished(temp);
}

/// \brief 改变标注状态
///
/// 当标签列表中的item发生改变时，便会调用该槽函数
void CentralWInit2D::changeShapeLabel(QListWidgetItem *item){
    
    //获得标签列表组件
    QListWidget* lw=item->listWidget();
    
    //定位改变item的位置
    int index=lw->row(item);
    
    //同步item的状态，如被隐藏，以及标注文字被改变等
    label->shapes[index]->isHide=!(item->checkState());
    label->shapes[index]->label=item->text();
    
    //更新
    label->update();
}

/// \brief 改变当前被选中的标注
///
/// 当标签列表中选中发生改变时，会调用该槽函数
void CentralWInit2D::changeSelected(){
    
    //获取标签列表组件
    QListWidget* lw=qobject_cast<QListWidget*>(sender());
    if(lw==nullptr){
        return;
    }
    int temp=lw->count();
    
    //同步选中状态，若被选中，则改变形状的填充状态为被选中，同时改变当前标注值即current。若不被选中，则反之
    for(int index=0; index<lw->count(); index++){
        // 防越界：当标签列表数量与形状数量不一致时，跳过无效索引
        if(index >= label->shapes.length()) continue;
        if(lw->item(index)->isSelected()){
            label->shapes[index]->isFill=true;
            temp=index;
        }
        else label->shapes[index]->isFill=false;
    }
    
    //若无被选中的标注，则更新current为-1；反之则为被选中的序号
    if(temp==lw->count()) label->current=-1;
    else if(temp < label->shapes.length()) label->current=temp;
    else label->current=-1;
    
    //改变current的同时，发出信号，使mainwindow改变为Focus状态，该状态下可对标注进行响应的更改
    if(label->current!=-1) emit selectedChanged(label->current,true);
    
    //更新
    label->update();

}


/// \brief 创建标注形状
///
/// 当触发创建各种形状时，会经过mainwindow调用该函数
void CentralWInit2D::createShape(My::shapeStatus s){
    
    //若是在创建形状的状态下改变创建的形状类型，若之前有未创建完的标注，则删掉
    if(label->status==My::BrushShape || label->status==My::RectangleShape || label->status==My::PolygonsShape || label->status==My::CircleShape){
        if(label->current!=-1){
            label->shapes.pop_back();
            label->current=-1;
        }
    }
    
    //同步更改label的状态
    label->status=s;

    // 根据形状类型设置鼠标样式：矩形时显示十字光标，否则恢复默认
    if(s==My::RectangleShape){
        label->setCursor(QCursor(Qt::CrossCursor));
    } else {
        label->unsetCursor();
    }
    
    //如果之前是选中状态即Focus状态，则发射信号，使mainwindow进入创建状态
    if(label->current!=-1)emit(selectedChanged(label->current,false));

    //更改current为-1；
    label->current=-1;
}

/// \brief 处理创建标注过程中的按键事件
///
/// 当是回车键和esc键时，mainwindow会将事件转发到这里来进行处理
void CentralWInit2D::keyPressHandle(int k){
    
    if(k==Qt::Key_Enter || k==Qt::Key_Return){
        
        //如果是创建形状状态
        if(label->status==My::PolygonsShape || label->status==My::BrushShape || label->status==My::CurveShape){
            if(label->current==-1)return;
            
            //如果当前已创建标注形状
            bool isOk;
            
            //提醒用户键入标注文字
            QString text=QInputDialog::getText(this,"label me!","Please input the label",QLineEdit::Normal,"",&isOk);
            
            if(isOk){
                
                //添加标注，同时发射信号，使标签列表组件同步的增加标注
                label->shapes[label->current]->label=text;
                emit(labelAdded(label->shapes[label->current],label->current));
                command->logAdd(label->current);
                
                //更改current为-1
                label->current=-1;
                return;
            }
        }
        return;
    }
    if(k==Qt::Key_Escape){
        
        //如果是在创建形状过程中
        if(label->status==My::PolygonsShape || label->status==My::CircleShape || label->status==My::RectangleShape || label->status==My::BrushShape || label->status==My::CurveShape){
            if(label->current==-1)return;
            
            //如果之前有创建的形状，则删掉
            else{
                label->shapes.removeLast();
                label->current=-1;
                label->update();
            }
        }
        return;
    }
}

/// \brief 改变标注文字
///
/// 当editlabel动作触发时，会经由mainwindow调用该函数
void CentralWInit2D::editLabel(){
    if(label->current!=-1){
        
        //用户键入想要更改的标注文字
        bool isOk;
        QString text=QInputDialog::getText(this,"label me!","Please input the label",QLineEdit::Normal,label->shapes[label->current]->label,&isOk);
        if(isOk){
            
            //命令栈记录当前更改
            command->logChange(label->current,label->shapes[label->current]->label,text);
            
            label->shapes[label->current]->label=text;     
            
            //发射label更改信号，使标签列表同步更改
            emit(labelChanged(label->current,label->shapes[label->current]));         
        }
    }
}

/// \brief 删除标注
///
/// 当deletepolygons动作被触发时，会经由mainwindow调用该函数
void CentralWInit2D::deleteLabel(){
    
    //若当前标注不为-1时，才能进行删除
    if(label->current!=-1){
        
        //提醒用户是否要删除
        int res=QMessageBox::warning(this,"Delete Label","Are you sure to delete this label?",QMessageBox::Ok | QMessageBox::Cancel,QMessageBox::Cancel);
        
        if(res==QMessageBox::Ok){
            
            //发射标注删除信号，使标签列表同步删除
            emit labelDeleted(label->current);
            
            //命令栈所用标注形状添加被删除的形状并记录
            trashshapes.append(label->shapes[label->current]);
            command->logDelete(label->current,trashshapes.length()-1);
            
            //移除标注，（不delete）
            label->shapes.removeAt(label->current);
            label->update();
        }
    }
}

/// \brief 编辑画刷大小
void CentralWInit2D::editBrush(){
    
    //当前状态为创建画刷形状
    if(label->status==My::BrushShape){
        
        //用户键入画刷大小
        bool isOk;
        QString text=QInputDialog::getText(this,"Edit Brush","Please input the Brush size",QLineEdit::Normal,QString("%1").arg(label->size),&isOk);
        if(isOk){
            
            //改变当前画刷大小
            label->size=text.toFloat();
        }
    }
}

/// \brief 编辑颜色
void CentralWInit2D::editColor(){
    
    //用户选择颜色
    QColor c=QColorDialog::getColor(Qt::white,this,"Edit Color");
    c.setAlpha(100);
    
    //改变当前颜色
    label->color=c;
}

/// \brief 放大功能
void CentralWInit2D::zoomIn(){
    
    //默认每次放大1.2倍
    label->zoomLevel*=1.20;
    
    label->update();
}

/// \brief 缩小功能
void CentralWInit2D::zoomOut(){
    
    //默认每次缩小0.8倍
    label->zoomLevel*=0.8;
    
    label->update();
}

/// \brief 恢复原始大小
void CentralWInit2D::originalSize(){
    //恢复图片原始大小，即改为1
    label->zoomLevel=1.0;
    
    label->update();
}

/// \brief 宽度适应主窗口
void CentralWInit2D::fitWindow(){
    //使图片宽度适应主窗口宽度
    label->zoomLevel=float(sarea->width())/float(label->pixmap->width());
    
    label->update();
}

/// \brief 放大镜功能
void CentralWInit2D::magnifier(bool b){
    //同步放大镜状态：是否开启
    label->MagniFier=b;
    
    label->update();
}

/// \brief 保存文件
void CentralWInit2D::save(const QString& fileName){
    
    //提醒用户是否要保存
    int res=QMessageBox::information(this,"Save File","Are you sure to save the changes ?",QMessageBox::Ok | QMessageBox::Cancel);
    if(res==QMessageBox::Ok){
        
        //调用Parse的函数，把新的标注信息写入文件中
        My::Parse::write(fileName,label->shapes);
    }
    return;
}


/// \brief 关闭文件
void CentralWInit2D::closeFile(){
    
    //初始化label的图片为空图片
    delete label->pixmap;
    label->pixmap=new QPixmap();
    
    //清空标注形状
    for(int i=0;i<label->shapes.length();i++){
        delete label->shapes[i];
        label->shapes[i]=nullptr;
    }
    label->shapes.clear();
    
    //清空撤销、重做用标注形状
//    for(int i=0;i<trashshapes.length();i++){
//        if(trashshapes[i]!=nullptr)
//            delete trashshapes[i];
//    }
    trashshapes.clear();
    
    //发送解析完毕信号，初始化标签列表
    QList<My::Shape*> temp;
    for(int i=0;i<label->shapes.length();i++){
        temp.push_back(label->shapes[i]);
    }

    emit(labelsFinished(temp));
    
    label->update();
    
    return;
}

/// \brief 隐藏标注
void CentralWInit2D::hidePolygons(){
    foreach(My::Shape2D* shape,label->shapes){
        shape->isHide=true;
    }
    label->update();
}

/// \brief 显示标注
void CentralWInit2D::showPolygons(){
    foreach(My::Shape2D* shape,label->shapes){
        shape->isHide=false;
    }
    label->update();
}

CentralWInit2D::~CentralWInit2D(){
    delete command;
    delete label;
    delete sarea;
}
