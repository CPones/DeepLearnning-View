/*!
* \file filesdwinit.cpp
* \brief 文件列表管理组件
* \author 王澳
* \date 2019.09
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

    //打开文件, 弹出文件选择对话框。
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
        dirName=fileInfo.absoluteDir().absolutePath();
        settings.setValue("openImageDir", dirName);
    }

    //递归遍历当前目录下的所有图片文件
    QStringList filters;
    QStringList fileNames;
    filters<<"*.jpg"<<"*.bmp"<<"*.jpeg"<<"*.png"<<"*.gif";
    QDirIterator iter(dirName,filters,QDir::Files,QDirIterator::Subdirectories);
    while(iter.hasNext()){
        iter.next();
        fileNames.append(iter.fileInfo().absoluteFilePath());
    }

    //移除之前目录里的图片列表
    lw->clear();

    //添加文件列表组件中的item
    int temp=0;
    for(int i=0;i<fileNames.length();i++){
        QListWidgetItem* item=new QListWidgetItem();
        item->setCheckState(Qt::CheckState::Unchecked);//设置item的勾选状态为未选中状态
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
    QDirIterator iter(dirName,filters,QDir::Files,QDirIterator::Subdirectories);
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
        item->setCheckState(Qt::CheckState::Unchecked);
        item->setText(fileNames[i]);
        lw->addItem(item);
    }
    lw->item(0)->setCheckState(Qt::CheckState::Checked);
    lw->setCurrentItem(lw->item(0));
    return true;
}


/// \brief 改变item的checkstate状态
///
/// 保证只有一个item为checked，后续可扩展开发
void FilesDWInit::changeState(QListWidgetItem* previous){
    if(previous==nullptr)return;
    previous->setCheckState(Qt::CheckState::Unchecked);
    lw->currentItem()->setCheckState(Qt::CheckState::Checked);
}


/// \brief 下一张图片
bool FilesDWInit::nextImage(QString& fileName){
    int index=lw->row(lw->currentItem());
    if(index<lw->count()-1){
        lw->setCurrentItem(lw->item(index+1));
        fileName=lw->item(index+1)->text();
        return true; // 成功切换到下一张
    }
    else{
        return false; // 已经是最后一张
    }
}

/// \brief 上一张图片
bool FilesDWInit::prevImage(QString& fileName){
    int index=lw->row(lw->currentItem());
    if(index>0){
        lw->setCurrentItem(lw->item(index-1));
        fileName=lw->item(index-1)->text();
        return true; // 成功切换到上一张
    }
    else{
        return false; // 已经是第一张
    }
}
