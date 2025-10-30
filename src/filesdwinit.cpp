/*!
* \file filesdwinit.cpp
* \brief 文件列表管理组件
* \author 陈攀
* \date 2025.10.01
*/

#include"mainwindow.h"
#include"FilesDWInit.h"
#include<QSettings>

/// \brief 界面初始化函数
void FilesDWInit::setUp(QMainWindow *w)
{
    dwFiles = new QDockWidget(w);
    dwFiles->setWindowTitle("File list");
    dwFiles->setObjectName("Files");
    w->addDockWidget(Qt::RightDockWidgetArea, dwFiles);
    lw=new QListWidget(dwFiles);
    dwFiles->setWidget(lw);
}


/// \brief 打开文件
bool FilesDWInit::openFile(QString &fileName, QString &dirName){

    //打开文件, 弹出文件选择对话框，支持打开默认的历史设置。
    QSettings settings("Labelme-DeepLearning","LabelMe");
    QString lastDir = settings.value("openImageDir", QDir::homePath()).toString();
    fileName=QFileDialog::getOpenFileName(this,"Open an Image",lastDir,\
                     "images(*.png *.bmp *.jpeg *.jpg *.gif)");
    if (fileName.isEmpty()){
        QMessageBox::information(this,"File!","Please select an Image");
        return false;
    }
    else{
        // 获取文件所在的目录路径
        QFileInfo fileInfo(fileName);
        dirName=fileInfo.absoluteDir().absolutePath();//获取文件夹的绝对路径
        settings.setValue("openImageDir", dirName);// 历史路径的设置
    }

    //递归遍历当前目录下的所有图片文件
    QStringList filters;
    QStringList fileNames;
    filters<<"*.jpg"<<"*.bmp"<<"*.jpeg"<<"*.png"<<"*.gif";
    QDirIterator iter(dirName,filters,QDir::Files,QDirIterator::Subdirectories);
    while(iter.hasNext()){
        iter.next();
        fileNames.append(iter.fileInfo().absoluteFilePath());//获取文件的绝对路径列表
    }

    //移除之前目录里的图片列表
    lw->clear();

    //添加文件列表组件中的item
    int temp=0;
    for(int i=0;i<fileNames.length();i++){
        QListWidgetItem* item=new QListWidgetItem();
        
        // 检查是否已有检测状态，如果有则恢复勾选状态
        if(detectionStates.contains(fileNames[i])){
            item->setCheckState(detectionStates[fileNames[i]] ? Qt::CheckState::Checked : Qt::CheckState::Unchecked);
        } else {
            item->setCheckState(Qt::CheckState::Unchecked);//设置item的勾选状态为未选中状态
        }
        
        item->setText(fileNames[i]);
        lw->addItem(item);
        // 若打开了文件夹的某张图像，文件列表设置为选中状态
        if(fileNames.at(i)==fileName){
            temp=i;
            item->setCheckState(Qt::CheckState::Checked);
        }
    }
    MainWindow* w=qobject_cast<MainWindow*>(parent());//获取主窗口的指针
    if(w->mode==My::TwoD)lw->setCurrentItem(lw->item(temp));//设置当前item为打开的图片文件
    return true;
}


/// \brief 打开文件夹
bool FilesDWInit::openDir(QString &fileName, QString &dirName){

    QSettings settings("Labelme-DeepLearning","LabelMe");
    QString lastDir = settings.value("openDirDir", QDir::homePath()).toString();
    dirName=QFileDialog::getExistingDirectory(this,"Open a directory",lastDir);
    if(dirName.isEmpty()){
        QMessageBox::information(this,"Directory!","Please select a directory");
        return false;
    }
    settings.setValue("openDirDir", dirName);
    QStringList filters;
    QStringList fileNames;
    filters<<"*.jpg"<<"*.bmp"<<"*.jpeg"<<"*.png"<<"*.gif";
    QDirIterator iter(dirName,filters,QDir::Files,QDirIterator::Subdirectories);// 递归所有子文件夹
    while(iter.hasNext()){
        iter.next();
        fileNames.append(iter.fileInfo().absoluteFilePath());
    }
    if(fileNames.length()==0){
        QMessageBox::warning(this,"Warning!","This directory doesn't have images");
        return false;
    }

    lw->clear();
    fileName=fileNames[0];
    for(int i=0;i<fileNames.length();i++){
        QListWidgetItem* item=new QListWidgetItem();
        
        // 检查是否已有检测状态，如果有则恢复勾选状态
        if(detectionStates.contains(fileNames[i])){
            item->setCheckState(detectionStates[fileNames[i]] ? Qt::CheckState::Checked : Qt::CheckState::Unchecked);
        } else {
            item->setCheckState(Qt::CheckState::Unchecked);
        }
        
        item->setText(fileNames[i]);
        lw->addItem(item);
    }
    lw->item(0)->setCheckState(Qt::CheckState::Checked);
    lw->setCurrentItem(lw->item(0));
    return true;
}


/// \brief 改变item的checkstate状态
///
/// 选中的item为checked，有检测结果的item为checked
void FilesDWInit::changeState(QListWidgetItem* previous){
    if(previous==nullptr){
        // 没有上一个条目则尽力确保当前条目为勾选
        if(lw && lw->currentItem()){
            lw->currentItem()->setCheckState(Qt::CheckState::Checked);
        }
        return;
    }
    
    // 根据检测状态设置之前项目的勾选状态，而不是强制取消勾选
    QString previousFileName = previous->text();
    if(detectionStates.contains(previousFileName)){
        previous->setCheckState(detectionStates[previousFileName] ? Qt::CheckState::Checked : Qt::CheckState::Unchecked);
    } else {
        previous->setCheckState(Qt::CheckState::Unchecked);
    }
    
    // 当前选中的项目始终设置为勾选（表示当前正在查看）
    if(lw && lw->currentItem()){
        lw->currentItem()->setCheckState(Qt::CheckState::Checked);
    }
}


/// \brief 下一张图片
bool FilesDWInit::nextImage(QString& fileName){
    if(!lw || !lw->currentItem()) return false;
    int index=lw->row(lw->currentItem());
    if(index<lw->count()-1){
        lw->setCurrentItem(lw->item(index+1));
        if(lw->item(index+1)) fileName=lw->item(index+1)->text();
        return true; // 成功切换到下一张
    }
    else{
        return false; // 已经是最后一张
    }
}

/// \brief 上一张图片
bool FilesDWInit::prevImage(QString& fileName){
    if(!lw || !lw->currentItem()) return false;
    int index=lw->row(lw->currentItem());
    if(index>0){
        lw->setCurrentItem(lw->item(index-1));
        if(lw->item(index-1)) fileName=lw->item(index-1)->text();
        return true; // 成功切换到上一张
    }
    else{
        return false; // 已经是第一张
    }
}

/// \brief 根据检测结果更新文件勾选状态
void FilesDWInit::updateFileCheckState(const QString& fileName, bool hasTargets){
    // 保存检测状态到内存
    detectionStates[fileName] = hasTargets;
    
    // 查找对应的文件项
    for(int i = 0; i < lw->count(); i++){
        QListWidgetItem* item = lw->item(i);
        if(item && item->text() == fileName){
            // 根据检测结果设置勾选状态：有目标勾选，无目标不勾选
            item->setCheckState(hasTargets ? Qt::Checked : Qt::Unchecked);
            break;
        }
    }
}
