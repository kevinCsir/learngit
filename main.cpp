#include <iostream>
#include <opencv2/opencv.hpp>
#include <string>
#include "ThreadPool.hpp"
void ChgImg(cv::VideoCapture &cap, std::function<void(cv::Mat &&p, int id)> fun)
{
    cv::Mat it;
    ThreadPool pool(4);
    int cnt = 0;
    while (cap.read(it))
    {
        pool.push([frame = it.clone(), &fun, Id = cnt]() mutable
                  { fun(std::move(frame), Id); });
        cnt++;
    }
    pool.waitAll();
}
void GetEdgeAndWrite(cv::Mat &&img, int id)
{
    std::cout<<"START: "<<id<<std::endl;
    std::cerr<<"QAQ\n";
    cv::Mat gray, edges;
    cv::cvtColor(img, gray, cv::COLOR_BGR2GRAY);
    cv::GaussianBlur(gray, gray, cv::Size(5, 5), 1.5);
    double lowThreshold = 20;
    double highThreshold = 120;
    cv::Canny(gray, edges, lowThreshold, highThreshold);
    std::string name = "./img/img_" + std::to_string(id) + ".jpg";
    cv::imwrite(name, edges);
    std::cout<<"END: "<<id<<std::endl;
}
int main()
{
    cv::VideoCapture cap("test.mp4");
    if (!cap.isOpened())
    {
        std::cerr << "无法打开视频" << std::endl;
        return -1;
    }
    ChgImg(cap, GetEdgeAndWrite);
    return 0;
}
