#include "CandidatesListWidget.h"
#include <QPainter>
#include <QMouseEvent>
#include <QHBoxLayout>
#include <QDebug>
#include <QtWidgets>

CandidatesListWidget::CandidatesListWidget(QWidget *parent) : QWidget(parent)
{
    lastPage = new QPushButton(this);
    nextPage= new QPushButton(this);

    lastPage->setText("<");
    nextPage->setText(">");
    lastPage->hide();
    nextPage->hide();


    lastPage->setMinimumSize(50,40);
    nextPage->setMinimumSize(50,40);

    nextPage->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Fixed);
    lastPage->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Fixed);

    connect(lastPage,&QPushButton::clicked,this,&CandidatesListWidget::onLastPage);
    connect(nextPage,&QPushButton::clicked,this,&CandidatesListWidget::onNextPage);

    QHBoxLayout * layout = new QHBoxLayout;
    layout->addWidget(lastPage);
    layout->addWidget(nextPage);
    layout->addItem(new QSpacerItem(80,40,QSizePolicy::Expanding,QSizePolicy::Minimum));
    layout->setSpacing(5);

    setLayout(layout);
//    setFont(QFont("Arial",20));

    lastPage->setEnabled(false);
    nextPage->setEnabled(false);
}

void CandidatesListWidget::setCandidatesList(const QStringList &texts)
{
    candidatesList = texts;
    pageIndex = 0;
    curIndex = 0;
    headTextIndex = 0;
    tailTextIndex = 0;
    textRects.clear();
    pageHeadIndex.clear();
    pageHeadIndex.append(0);
    update();
}

void CandidatesListWidget::onLastPage()
{
    if(pageIndex == 0)
        return;

    --pageIndex;

    headTextIndex = pageHeadIndex.at(pageIndex);

    if(pageIndex == 0)
        lastPage->setEnabled(false);

    update();
}

void CandidatesListWidget::clear()
{

}

void CandidatesListWidget::onNextPage()
{
    if(tailTextIndex >= candidatesList.size() - 1)
        return;

    lastPage->setEnabled(true);

    headTextIndex = tailTextIndex + 1;
    ++pageIndex;

    if(pageIndex >= pageHeadIndex.size())
        pageHeadIndex.append(headTextIndex);

    update();
}

//void CandidatesListWidget::paintEvent(QPaintEvent *event)
//{
//    Q_UNUSED(event)

//    QPainter painter(this);

//    QFont font("Microsoft YaHei",18);
//    painter.setFont(font);

//    QRect rectText = nextPage->geometry();
//    rectText.setLeft(rectText.right() + 20);
//    rectText.setRight(width());

//    textRects.clear();
//    int i;
//    for(i = headTextIndex;i < candidatesList.size();++i)
//    {
//        if(i == headTextIndex)
//            painter.setPen(QColor(Qt::white));
//        else
//            painter.setPen(QColor(121,193,59));

//        QString strTextDraw = /*QString::number(i - headTextIndex + 1) + "." + */candidatesList[i];

//        QRect br = painter.boundingRect(rectText,Qt::AlignLeft | Qt::AlignVCenter,strTextDraw);

//        if(br.right() + 30 >= width())
//        {
//            nextPage->setEnabled(true);
//            break;
//        }
//        else
//            painter.drawText(rectText,Qt::AlignLeft | Qt::AlignVCenter,strTextDraw);

//        textRects.append(br);
//        tailTextIndex = i;

//        rectText.translate(br.width() + 30,0);
//    }

//    if(i >= candidatesList.size())
//        nextPage->setEnabled(false);
//}




void CandidatesListWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);


    if(candidatesList.size() != 0){
        lastPage->show();
        nextPage->show();
    }else {
        lastPage->hide();
        nextPage->hide();
    }

    QPainter painter(this);
    QFont font("Microsoft YaHei", 18);
    painter.setFont(font);

    // 获取按钮的位置，用于确定绘制的起点
    QRect rectText = nextPage->geometry();
    rectText.setLeft(rectText.right() + 20);
    rectText.setRight(width());

    textRects.clear(); // 清空之前的文本边界缓存
    bool hasMoreToDraw = false; // 标记是否有剩余未绘制的内容

    for (int i = headTextIndex; i < candidatesList.size(); ++i)
    {
        // 设置当前绘制项的颜色
        painter.setPen(i == headTextIndex ? QColor(Qt::white) : QColor(121, 193, 59));

        // 获取文本绘制边界
        QString strTextDraw = candidatesList[i];
        QRect textBound = painter.boundingRect(rectText, Qt::AlignLeft | Qt::AlignVCenter, strTextDraw);

        // 检查是否超出可绘制区域
        if (textBound.right() + 30 > width())
        {
            hasMoreToDraw = true; // 超出绘制范围，标记为有更多内容
            break;
        }

        // 绘制文本
        painter.drawText(rectText, Qt::AlignLeft | Qt::AlignVCenter, strTextDraw);

        // 更新缓存和绘制位置
        textRects.append(textBound);
        tailTextIndex = i;
        rectText.translate(textBound.width() + 50, 0);//改为50
        //linux系统下谷歌输入法报错： TestKeyboardd: share/matrixsearch.cpp:1743：size_t ime_pinyin::MatrixSearch::get_lpis(const uint16*, size_t, ime_pinyin::LmaPsbItem*, size_t, const char16*, bool): 假设 ‘remain_num > 0’ 失败。
    }

    // 更新翻页按钮状态
    nextPage->setEnabled(hasMoreToDraw);
    lastPage->setEnabled(headTextIndex > 0);
}






void CandidatesListWidget::mousePressEvent(QMouseEvent *e)
{
    for(int i = 0;i < textRects.size();++i)
    {
        if(textRects[i].contains(e->pos()))
            chooseText(headTextIndex + i);
    }
}
