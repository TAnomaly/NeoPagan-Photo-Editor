int main() {
    cv::Mat image = cv::imread("laura.jpg");
    cv::Mat image2 = cv::imread("linus.jpg");
    if(image.empty() || image2.empty()) {
        std::cerr << "Resim yüklenemedi!\n";
        return -1;
    }

    cv::Mat rotatedImage;
    cv::rotate(image, rotatedImage, cv::ROTATE_90_CLOCKWISE);

    int renk_kanali = rotatedImage.channels();
    std::cout << "Renk kanalları: " << renk_kanali << std::endl;

    uchar* piksel_erisim = rotatedImage.data;
    int total = rotatedImage.rows * rotatedImage.cols * renk_kanali;

    for(int i = 0; i < total; i++) {
        piksel_erisim[i] = 255 - piksel_erisim[i]; // Negatif
    }

    // Eğer boyutlar farklıysa resize
    if(rotatedImage.size() != image2.size() || rotatedImage.type() != image2.type()) {
        cv::resize(rotatedImage, image2, image2.size());
    }

    // rotatedImage'i image2 üzerine kopyala
    rotatedImage.copyTo(image2);

    // Kaydet
    cv::imwrite("linus.jpg", image2);

    // Göster
    cv::imshow("Negatif ve 90° Döndürülmüş Görüntü", image2);
    cv::waitKey(0);
    cv::destroyAllWindows();

    return 0;
}
