# Task 6 – Image Formats and Preprocessing

## 1. Objective

The objective of this task was to understand image formats and implement basic image preprocessing using the existing WarCase C++ preprocessing implementation.

A sample everyday-object image (`phone.webp`) was used for practical testing.

## 2. Input Image

- File: `phone.webp`
- Format: WebP
- Original dimensions: 1707 × 1690 pixels
- Color channels: 3

The image was loaded using OpenCV's `cv::imread()` function.

## 3. Image Resizing

The existing WarCase Preprocessor calculates a scaling factor using the smaller of the target-width and target-height ratios.

The target dimensions were 640 × 640 pixels.

The resized image dimensions were approximately 640 × 634 pixels, preserving the original aspect ratio.

## 4. Letterboxing

The resized image was placed on a 640 × 640 canvas using `cv::copyMakeBorder()`.

The padding color was grey:

- B = 114
- G = 114
- R = 114

The resulting image had 3 pixels of padding at the top and bottom.

## 5. Color Conversion

The input image was loaded in BGR format by OpenCV.

The existing implementation converted it to RGB using:

`cv::cvtColor(padded_, rgb_, cv::COLOR_BGR2RGB);`

## 6. Normalization

The image was converted to 32-bit floating-point format and normalized using a scale factor of 1/255.

This changed the pixel-value range from [0, 255] to [0, 1].

## 7. HWC-to-CHW Transformation

The implementation rearranged the image from interleaved RGB (HWC) format into separate Red, Green, and Blue planes (CHW).

The final tensor contained:

- Red plane: 409,600 values
- Green plane: 409,600 values
- Blue plane: 409,600 values
- Total: 1,228,800 values

## 8. Practical Implementation

The existing WarCase implementation was used from:

`src/detector/src/preprocessor.cpp`

A separate test driver, `test_preprocessor.cpp`, loaded the sample image and called the existing `detector::Preprocessor::preprocess()` method.

The test driver also inspected tensor values and reconstructed an image for visual verification.

## 9. Execution Results

| Parameter | Result |
|---|---|
| Original dimensions | 1707 × 1690 |
| Target dimensions | 640 × 640 |
| Resize scale | 0.374927 |
| Horizontal padding offset | 0 |
| Vertical padding offset | 3 |
| Tensor elements | 1,228,800 |
| Minimum normalized value | 0.0 |
| Maximum normalized value | 1.0 |
| Padding pixel value | 0.447059 in each channel |

A sample tensor pixel at (320, 320) returned:

- Red: 0.341176
- Green: 0.588235
- Blue: 0.772549

The reconstructed output image was saved as `output/phone_preprocessed.png`.

## 10. Conclusion

The practical test successfully executed the existing WarCase C++ preprocessing pipeline on a WebP sample image.

Image loading, resizing, letterboxing, color conversion, normalization, and HWC-to-CHW tensor transformation were verified.

The output dimensions and tensor values were checked successfully.
