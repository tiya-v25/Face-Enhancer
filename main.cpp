#include <opencv2/opencv.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <iostream>
#include <string>

using namespace cv;
using namespace std;

class FaceEnhancer {
private:
    Mat inputImage;
    Mat enhancedImage;
    
public:
    // Load image
    bool loadImage(const string& filename) {
        inputImage = imread(filename);
        if (inputImage.empty()) {
            cout << "Error: Could not load image " << filename << endl;
            return false;
        }
        cout << "Image loaded successfully: " << filename << endl;
        return true;
    }
    
    // Apply unsharp masking for sharpening
    Mat applyUnsharpMask(const Mat& img, double sigma, double amount) {
        Mat blurred, sharpened;
        GaussianBlur(img, blurred, Size(), sigma);
        addWeighted(img, 1.0 + amount, blurred, -amount, 0, sharpened);
        return sharpened;
    }
    
    // Enhance contrast using CLAHE (Contrast Limited Adaptive Histogram Equalization)
    Mat enhanceContrast(const Mat& img) {
        Mat lab, enhanced;
        cvtColor(img, lab, COLOR_BGR2Lab);
        
        vector<Mat> channels;
        split(lab, channels);
        
        Ptr<CLAHE> clahe = createCLAHE(2.0, Size(8, 8));
        clahe->apply(channels[0], channels[0]);
        
        merge(channels, lab);
        cvtColor(lab, enhanced, COLOR_Lab2BGR);
        
        return enhanced;
    }
    
    // Denoise the image
    Mat denoiseImage(const Mat& img) {
        Mat denoised;
        fastNlMeansDenoisingColored(img, denoised, 10, 10, 7, 21);
        return denoised;
    }
    
    // Apply bilateral filter for edge-preserving smoothing
    Mat applyBilateralFilter(const Mat& img) {
        Mat filtered;
        bilateralFilter(img, filtered, 9, 75, 75);
        return filtered;
    }
    
    // Adjust brightness and contrast
    Mat adjustBrightnessContrast(const Mat& img, double alpha, int beta) {
        Mat adjusted;
        img.convertTo(adjusted, -1, alpha, beta);
        return adjusted;
    }
    
    // Main enhancement pipeline
    Mat enhanceFace(int method = 1) {
        if (inputImage.empty()) {
            cout << "Error: No image loaded!" << endl;
            return Mat();
        }
        
        Mat result = inputImage.clone();
        
        switch(method) {
            case 1: // Full enhancement pipeline
                cout << "Applying full enhancement pipeline..." << endl;
                result = denoiseImage(result);
                result = enhanceContrast(result);
                result = applyUnsharpMask(result, 1.5, 0.8);
                result = adjustBrightnessContrast(result, 1.1, 10);
                break;
                
            case 2: // Sharpening focused
                cout << "Applying sharpening enhancement..." << endl;
                result = applyUnsharpMask(result, 2.5, 2.0);
                result = enhanceContrast(result);
                break;
                
            case 3: // Denoising focused
                cout << "Applying denoising enhancement..." << endl;
                result = denoiseImage(result);
                result = applyBilateralFilter(result);
                result = enhanceContrast(result);
                break;
                
            case 4: // Contrast focused
                cout << "Applying contrast enhancement..." << endl;
                result = enhanceContrast(result);
                result = adjustBrightnessContrast(result, 1.15, 15);
                break;
                
            default:
                cout << "Invalid method. Using default enhancement." << endl;
                result = enhanceContrast(result);
        }
        
        enhancedImage = result;
        return result;
    }
    
    // Save the enhanced image
    bool saveImage(const string& filename) {
        if (enhancedImage.empty()) {
            cout << "Error: No enhanced image to save!" << endl;
            return false;
        }
        
        bool success = imwrite(filename, enhancedImage);
        if (success) {
            cout << "Enhanced image saved: " << filename << endl;
        } else {
            cout << "Error: Could not save image!" << endl;
        }
        return success;
    }
    
    // Display images side by side
    void displayComparison() {
        if (inputImage.empty() || enhancedImage.empty()) {
            cout << "Error: Images not available for display!" << endl;
            return;
        }
        
        Mat comparison;
        hconcat(inputImage, enhancedImage, comparison);
        
        namedWindow("Before (Left) vs After (Right)", WINDOW_NORMAL);
        imshow("Before (Left) vs After (Right)", comparison);
        
        cout << "Press any key to close the window..." << endl;
        waitKey(0);
        destroyAllWindows();
    }
};

int main(int argc, char** argv) {
    cout << "====================================" << endl;
    cout << "     Face Enhancement Tool v1.0     " << endl;
    cout << "====================================" << endl;
    
    FaceEnhancer enhancer;
    
    string inputFile, outputFile;
    int method = 1;
    
    // Parse command line arguments
    if (argc >= 2) {
        inputFile = argv[1];
    } else {
        cout << "\nEnter input image path: ";
        cin >> inputFile;
    }
    
    if (argc >= 3) {
        outputFile = argv[2];
    } else {
        outputFile = "enhanced_" + inputFile;
        cout << "Output will be saved as: " << outputFile << endl;
    }
    
    if (argc >= 4) {
        method = stoi(argv[3]);
    } else {
        cout << "\nSelect enhancement method:" << endl;
        cout << "1. Full Enhancement (denoise + contrast + sharpen)" << endl;
        cout << "2. Sharpening Focused" << endl;
        cout << "3. Denoising Focused" << endl;
        cout << "4. Contrast Focused" << endl;
        cout << "Enter method (1-4): ";
        cin >> method;
    }
    
    // Load image
    if (!enhancer.loadImage(inputFile)) {
        return -1;
    }
    
    // Enhance the face
    cout << "\nProcessing..." << endl;
    Mat result = enhancer.enhanceFace(method);
    
    if (result.empty()) {
        cout << "Enhancement failed!" << endl;
        return -1;
    }
    
    // Save the result
    enhancer.saveImage(outputFile);
    
    // Display comparison
    cout << "\nDisplaying results..." << endl;
    enhancer.displayComparison();
    
    cout << "\n====================================" << endl;
    cout << "Enhancement completed successfully!" << endl;
    cout << "====================================" << endl;
    
    return 0;
}