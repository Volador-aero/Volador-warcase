#include "detector/preprocessor.hpp"

#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>

int main()
{
    // 1. Define input and output paths
    const std::string input_path =
        "task6_preprocessing/input/phone.webp";

    const std::string output_path =
        "task6_preprocessing/output/phone_preprocessed.png";

    const int target_width = 640;
    const int target_height = 640;

    // 2. Read the original image
    cv::Mat image = cv::imread(input_path);

    if (image.empty())
    {
        std::cerr << "Error: Could not load input image.\n";
        return 1;
    }

    std::cout << "Image loaded successfully!\n\n";

    std::cout << "Original width: " << image.cols << "\n";
    std::cout << "Original height: " << image.rows << "\n";
    std::cout << "Original channels: " << image.channels() << "\n";

    // 3. Create the actual WarCase Preprocessor
    detector::Preprocessor preprocessor(
        target_width,
        target_height
    );

    // 4. Prepare output variables
    std::vector<float> output_tensor;
    detector::PreprocessingInfo info;

    // 5. Execute actual WarCase preprocessing
    preprocessor.preprocess(
        image,
        output_tensor,
        info
    );

    if (output_tensor.empty())
    {
        std::cerr << "Error: Preprocessing failed.\n";
        return 1;
    }

    // 6. Display preprocessing information
    std::cout << "\n--- Preprocessing Information ---\n";

    std::cout << "Original width: "
              << info.orig_w << "\n";

    std::cout << "Original height: "
              << info.orig_h << "\n";

    std::cout << std::fixed << std::setprecision(6);

    std::cout << "Resize scale: "
              << info.scale << "\n";

    std::cout << "Horizontal padding offset: "
              << info.pad_x << "\n";

    std::cout << "Vertical padding offset: "
              << info.pad_y << "\n";

    // 7. Verify output tensor
    size_t spatial_size =
        target_width * target_height;

    std::cout << "\n--- Tensor Information ---\n";

    std::cout << "Expected tensor elements: "
              << 3 * spatial_size << "\n";

    std::cout << "Actual tensor elements: "
              << output_tensor.size() << "\n";

    auto min_max = std::minmax_element(
        output_tensor.begin(),
        output_tensor.end()
    );

    std::cout << "Minimum normalized value: "
              << *min_max.first << "\n";

    std::cout << "Maximum normalized value: "
              << *min_max.second << "\n";

    // 8. Inspect the top-left padding pixel
    std::cout << "\n--- Padding Pixel (0,0) ---\n";

    std::cout << "R: "
              << output_tensor[0] << "\n";

    std::cout << "G: "
              << output_tensor[spatial_size] << "\n";

    std::cout << "B: "
              << output_tensor[2 * spatial_size] << "\n";
    // 9. Inspect one pixel from the RGB planes
	int sample_x = 320;
	int sample_y = 320;

	size_t sample_index =
	    sample_y * target_width + sample_x;

	std::cout << "\n--- RGB Tensor Sample at (320, 320) ---\n";

	std::cout << "Red: "
		  << output_tensor[sample_index] << "\n";

	std::cout << "Green: "
		  << output_tensor[spatial_size + sample_index] << "\n";

	std::cout << "Blue: "
		  << output_tensor[2 * spatial_size + sample_index] << "\n";
    // 9. Reconstruct a visual image from the CHW tensor
    // OpenCV imwrite expects BGR ordering.

    cv::Mat reconstructed(
        target_height,
        target_width,
        CV_8UC3
    );

    for (int y = 0; y < target_height; y++)
    {
        for (int x = 0; x < target_width; x++)
        {
            size_t index = y * target_width + x;

            float r = output_tensor[index];
            float g = output_tensor[spatial_size + index];
            float b = output_tensor[2 * spatial_size + index];

            reconstructed.at<cv::Vec3b>(y, x) =
                cv::Vec3b(
                    cv::saturate_cast<uchar>(b * 255.0f),
                    cv::saturate_cast<uchar>(g * 255.0f),
                    cv::saturate_cast<uchar>(r * 255.0f)
                );
        }
    }

    // 10. Save reconstructed image
    if (!cv::imwrite(output_path, reconstructed))
    {
        std::cerr << "Error: Could not save output image.\n";
        return 1;
    }

    std::cout << "\nProcessed image saved successfully!\n";
    std::cout << "Output: " << output_path << "\n";

    std::cout << "\nPreprocessing completed successfully!\n";

    return 0;
}

