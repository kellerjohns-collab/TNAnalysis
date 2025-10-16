#ifndef TN_PLOTCONSTANTS_
#define TN_PLOTCONSTANTS_

#include <cstdint>

namespace TNAnalysis
{

constexpr float HIDDEN_BIN_VALUE = -100;
constexpr int RATIO_DIVISIONS = 6;
constexpr int RATIO_DIVISIONS_MIDDLE = 4;
constexpr int MORE_DIVISIONS = 9999;

constexpr float PLOT_DEFAULT_RANGE_MIN = 1e-7;
constexpr float PLOT_DEFAULT_RANGE_LOG_MIN = 1e-2;
constexpr float PLOT_DEFAULT_RANGE_SCALE_MIN = 0.9;
constexpr float PLOT_DEFAULT_RANGE_SCALE_MAX = 1.4;
constexpr float PLOT_EXTENDED_RANGE_SCALE_MAX = 1.5;
constexpr float PLOT_DEFAULT_RANGE_LOG_SCALE_OFFSET_MIN = 0.5;
constexpr float PLOT_DEFAULT_RANGE_LOG_SCALE_OFFSET_MAX = 2.5;
constexpr float RATIO_DEFAULT_RANGE_MIN = 0.5001;
constexpr float RATIO_DEFAULT_RANGE_MAX = 1.4999;
constexpr float RATIO_DEFAULT_RANGE_MIN_LARGE = 0.0001;
constexpr float RATIO_DEFAULT_RANGE_MAX_LARGE = 1.9999;
constexpr float RATIO_SYS_RANGE_MIN = 0.95;
constexpr float RATIO_SYS_RANGE_MAX = 1.05;
constexpr float RATIO_SYS_RANGE_MIN_LARGE = 0.80;
constexpr float RATIO_SYS_RANGE_MAX_LARGE = 1.195;

constexpr int CANVAS_HEIGHT_SQUARE = 600;
constexpr int CANVAS_HEIGHT_RECTANGLE = 450;
constexpr int CANVAS_HEIGHT_WIDE = 600;
constexpr int CANVAS_WIDTH_SQUARE = 600;
constexpr int CANVAS_WIDTH_RECTANGLE = 600;
constexpr int CANVAS_WIDTH_WIDE = 1200;

constexpr float RATIO_SIZE = 0.3;
constexpr float RATIO_SIZE_RECTANGLE = 0.35;
constexpr float RATIO_SIZE_LARGE = 0.4;
constexpr float RATIO_SIZE_DOUBLE_MIDDLE = 0.155;
constexpr float RATIO_SIZE_DOUBLE_BOTTOM = 0.25;
constexpr float RATIO_SMALL_DIFFERENCE = 0.075;

constexpr float PAD_MARGIN_BOTTOM = 0.1075;
constexpr float PAD_MARGIN_BOTTOM_RATIO = 0.01;
constexpr float PAD_MARGIN_TOP = 0.0565;
constexpr float PAD_MARGIN_TOP_RECTANGLE = 0.03;
constexpr float PAD_MARGIN_TOP_RATIO = 0.08;
constexpr float PAD_MARGIN_TOP_RATIO_DOUBLE = 0.09;
constexpr float PAD_MARGIN_LEFT = 0.16;
constexpr float PAD_MARGIN_RIGHT = 0.05;
constexpr float PAD_MARGIN_SPECIAL = 0.15;
constexpr float RATIO_MARGIN_BOTTOM = 0.35;
constexpr float RATIO_MARGIN_BOTTOM_RECTANGLE = 0.25;
constexpr float RATIO_MARGIN_BOTTOM_LARGE = 0.25;
constexpr float RATIO_MARGIN_BOTTOM_DOUBLE_MIDDLE = 0.005;
constexpr float RATIO_MARGIN_BOTTOM_DOUBLE_BOTTOM = 0.37;
constexpr float RATIO_MARGIN_TOP = 0.01;
constexpr float RATIO_MARGIN_TOP_DOUBLE = 0.005;
constexpr float RATIO_BUFFER = 0.025;
constexpr float RATIO_BUFFER_RECTANGLE = 0.065;
constexpr float RATIO_BUFFER_DOUBLE = 0.03;
constexpr float MARGIN_VERTICAL_SCALE = 1.5;

constexpr float MARKER_SIZE = 0.8;
constexpr float MARKER_SIZE_LARGE = 1.0;

constexpr int16_t HATCHES_SPACING = 5;
constexpr float HATCHES_SPACING_SYS = 0.75;

constexpr int16_t DEFAULT_FONT = 42;
constexpr int16_t ATLAS_FONT = 72;

constexpr float TEXT_SIZE = 0.044;
constexpr float TEXT_SIZE_SMALLER = 0.03465;
constexpr float TEXT_SIZE_LARGER = 0.0462;
constexpr float TEXT_SIZE_TITLE = 0.0385;
constexpr float TEXT_SIZE_FOR_RATIO = 0.0385;
constexpr float TEXT_SIZE_VERTICAL_SCALE = 1.5;

constexpr float TEXT_ATLAS = 0.14;
constexpr float TEXT_ATLAS_LARGER = 0.1375;
constexpr float TEXT_ATLAS_FOR_RATIO = 0.133;
constexpr float TEXT_OFFSET_2D = 0.35;
constexpr float LABEL_OFFSET = 0.005;
constexpr float LABEL_OFFSET_VERTICAL = 0.0085;
constexpr float TITLE_OFFSET = 1.4;
constexpr float TITLE_OFFSET_THRESHOLD = 1e3;
constexpr float TITLE_OFFSET_THRESHOLD_HIGH = 1e6;
constexpr float TITLE_OFFSET_SCALE = 1.25;
constexpr float EXTRA_LABEL_OFFSET = 0.25;

constexpr float LABEL_LINE_SIZE = 0.045;
constexpr float LEGEND_LINE_SIZE = 0.0375;

constexpr float DEFAULT_LABEL_X = 0.20;
constexpr float DEFAULT_LABEL_Y = 0.89;
constexpr float DEFAULT_LABEL_X_2D = 0.14;
constexpr float DEFAULT_LABEL_Y_2D = 0.935;
constexpr float DEFAULT_LABEL_Y_BOTTOM = 0.49;
constexpr float DEFAULT_LABEL_Y_FOR_RATIO = 0.2425;
constexpr float DEFAULT_LEGEND_X = 0.7;
constexpr float DEFAULT_LEGEND_Y = 0.92;
constexpr float DEFAULT_LEGEND_WIDTH = 0.2;
constexpr float DEFAULT_LEGEND_WIDTH_WIDE = 0.4;
constexpr float DEFAULT_LEGEND_SEPARATION_WIDE = 0.3;

constexpr float ARROW_OFFSET_1 = 0.20;
constexpr float ARROW_OFFSET_2 = 0.01;
constexpr float ARROW_SIZE = 0.012;

}; // namespace TNAnalysis

#endif // TN_PLOTCONSTANTS_
