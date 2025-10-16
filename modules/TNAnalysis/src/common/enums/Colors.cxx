#include "common/enums/Colors.h"

#include <TColor.h>
#include <TStyle.h>

#include <cstddef>
#include <cstdint>
#include <vector>

namespace TNAnalysis
{

void Color::setup()
{
    new TColor(Green, 154. / 255, 245. / 255, 164. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(Yellow, 255. / 255, 255. / 255, 179. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(Purple, 190. / 255, 186. / 255, 218. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(Red, 251. / 255, 128. / 255, 114. / 255);    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(Blue, 128. / 255, 177. / 255, 211. / 255);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(Orange, 250. / 255, 176. / 255, 124. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(Pink, 228. / 255, 170. / 255, 208. / 255);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(Cyan, 158. / 255, 207. / 255, 241. / 255);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(Gray, 215. / 255, 215. / 255, 215. / 255);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    new TColor(GreenDarker, 116. / 255, 184. / 255, 124. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(YellowDarker, 217. / 255, 222. / 255, 122. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(PurpleDarker, 151. / 255, 132. / 255, 173. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(RedDarker, 209. / 255, 106. / 255, 94. / 255);     // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(BlueDarker, 100. / 255, 137. / 255, 163. / 255);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(OrangeDarker, 207. / 255, 146. / 255, 103. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(PinkDarker, 173. / 255, 130. / 255, 158. / 255);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(CyanDarker, 130. / 255, 167. / 255, 193. / 255);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(GrayDarker, 200. / 255, 200. / 255, 200. / 255);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    new TColor(AltDeepRed, 215. / 255, 48. / 255, 39. / 255);      // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AltRed, 252. / 255, 141. / 255, 89. / 255);         // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AltPaleRed, 253. / 255, 219. / 255, 199. / 255);    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AltPaleYellow, 254. / 255, 224. / 255, 144. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AltDeepBlue, 69. / 255, 117. / 255, 180. / 255);    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AltBlue, 145. / 255, 191. / 255, 219. / 255);       // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AltPaleBlue, 224. / 255, 243. / 255, 248. / 255);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AltDeepPurple, 118. / 255, 42. / 255, 131. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AltPurple, 175. / 255, 141. / 255, 195. / 255);     // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AltPalePurple, 231. / 255, 212. / 255, 232. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AltDeepGreen, 27. / 255, 120. / 255, 55. / 255);    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AltGreen, 127. / 255, 191. / 255, 123. / 255);      // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AltPaleGreen, 217. / 255, 240. / 255, 211. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    new TColor(AltDeepRedDarker, 178. / 255, 24. / 255, 43. / 255);      // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AltRedDarker, 239. / 255, 138. / 255, 98. / 255);         // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AltPaleYellowDarker, 204. / 255, 183. / 255, 120. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AltDeepBlueDarker, 33. / 255, 102. / 255, 172. / 255);    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AltBlueDarker, 103. / 255, 169. / 255, 207. / 255);       // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AltPaleBlueDarker, 209. / 255, 229. / 255, 240. / 255);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AltDeepGreenDarker, 1. / 255, 102. / 255, 94. / 255);     // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AltGreenDarker, 90. / 255, 180. / 255, 172. / 255);       // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AltPaleGreenDarker, 199. / 255, 234. / 255, 229. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    new TColor(AtlasBlue, 87. / 255, 144. / 255, 252. / 255);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AtlasYellow, 255. / 255, 169. / 255, 14. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AtlasRed, 228. / 255, 37. / 255, 54. / 255);     // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AtlasGray, 148. / 255, 164. / 255, 162. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AtlasPurple, 150. / 255, 74. / 255, 139. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AtlasBrown, 169. / 255, 107. / 255, 89. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AtlasOrange, 255. / 255, 94. / 255, 2. / 255);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AtlasGreen, 173. / 255, 173. / 255, 125. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AtlasCyan, 146. / 255, 218. / 255, 221. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    new TColor(AtlasBlueDarker, 63. / 255, 144. / 255, 218. / 255);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AtlasYellowDarker, 248. / 255, 156. / 255, 32. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AtlasRedDarker, 189. / 255, 31. / 255, 1. / 255);      // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AtlasGrayDarker, 113. / 255, 117. / 255, 129. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AtlasPurpleDarker, 131. / 255, 45. / 255, 182. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AtlasBrownDarker, 169. / 255, 107. / 255, 89. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AtlasOrangeDarker, 231. / 255, 99. / 255, 0. / 255);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AtlasGreenDarker, 185. / 255, 172. / 255, 112. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(AtlasCyanDarker, 134. / 255, 200. / 255, 221. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    // ─── CVD-SAFE MICRO-SHADES ────────────────────────────────────────────────
    // micro_cvd_purple
    new TColor(MicroCvdPurple1, 239. / 255, 182. / 255, 214. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdPurple2, 231. / 255, 148. / 255, 193. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdPurple3, 204. / 255, 121. / 255, 167. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdPurple4, 161. / 255, 82. / 255, 127. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdPurple5, 125. / 255, 53. / 255, 96. / 255);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    // micro_cvd_turquoise
    new TColor(MicroCvdTurquoise1, 163. / 255, 228. / 255, 215. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdTurquoise2, 72. / 255, 201. / 255, 176. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdTurquoise3, 67. / 255, 186. / 255, 143. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdTurquoise4, 0. / 255, 158. / 255, 115. / 255);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdTurquoise5, 20. / 255, 143. / 255, 119. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    // micro_cvd_blue
    new TColor(MicroCvdBlue1, 231. / 255, 244. / 255, 255. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdBlue2, 188. / 255, 225. / 255, 255. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdBlue3, 125. / 255, 204. / 255, 255. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdBlue4, 86. / 255, 180. / 255, 233. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdBlue5, 9. / 255, 139. / 255, 217. / 255);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    // micro_cvd_orange
    new TColor(MicroCvdOrange1, 255. / 255, 213. / 255, 175. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdOrange2, 252. / 255, 176. / 255, 118. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdOrange3, 240. / 255, 145. / 255, 99. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdOrange4, 193. / 255, 119. / 255, 84. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdOrange5, 157. / 255, 101. / 255, 76. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    // micro_cvd_green
    new TColor(MicroCvdGreen1, 221. / 255, 255. / 255, 160. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdGreen2, 189. / 255, 236. / 255, 111. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdGreen3, 151. / 255, 206. / 255, 47. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdGreen4, 109. / 255, 159. / 255, 6. / 255);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdGreen5, 78. / 255, 119. / 255, 5. / 255);    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    // micro_cvd_gray
    new TColor(MicroCvdGray1, 245. / 255, 245. / 255, 245. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdGray2, 214. / 255, 214. / 255, 214. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdGray3, 183. / 255, 183. / 255, 183. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdGray4, 139. / 255, 139. / 255, 139. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroCvdGray5, 97. / 255, 97. / 255, 97. / 255);    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    // ─── STANDARD MICRO-SHADES ────────────────────────────────────────────────

    // micro_purple
    new TColor(MicroPurple1, 218. / 255, 218. / 255, 235. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroPurple2, 188. / 255, 189. / 255, 220. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroPurple3, 158. / 255, 154. / 255, 200. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroPurple4, 128. / 255, 125. / 255, 186. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroPurple5, 106. / 255, 81. / 255, 163. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    // micro_blue
    new TColor(MicroBlue1, 239. / 255, 243. / 255, 255. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroBlue2, 198. / 255, 219. / 255, 239. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroBlue3, 158. / 255, 202. / 255, 225. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroBlue4, 107. / 255, 174. / 255, 214. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroBlue5, 66. / 255, 146. / 255, 198. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    // micro_orange
    new TColor(MicroOrange1, 254. / 255, 237. / 255, 160. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroOrange2, 254. / 255, 196. / 255, 79. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroOrange3, 253. / 255, 174. / 255, 107. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroOrange4, 254. / 255, 153. / 255, 41. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroOrange5, 255. / 255, 127. / 255, 0. / 255);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    // micro_green
    new TColor(MicroGreen1, 199. / 255, 233. / 255, 192. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroGreen2, 161. / 255, 217. / 255, 155. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroGreen3, 116. / 255, 196. / 255, 118. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroGreen4, 65. / 255, 171. / 255, 93. / 255);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroGreen5, 35. / 255, 139. / 255, 69. / 255);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    // micro_brown
    new TColor(MicroBrown1, 216. / 255, 199. / 255, 190. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroBrown2, 202. / 255, 169. / 255, 149. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroBrown3, 183. / 255, 133. / 255, 96. / 255);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroBrown4, 158. / 255, 92. / 255, 0. / 255);    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroBrown5, 125. / 255, 50. / 255, 0. / 255);    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    // micro_gray
    new TColor(MicroGray1, 217. / 255, 217. / 255, 217. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroGray2, 189. / 255, 189. / 255, 189. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroGray3, 150. / 255, 150. / 255, 150. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroGray4, 115. / 255, 115. / 255, 115. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    new TColor(MicroGray5, 82. / 255, 82. / 255, 82. / 255);    // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)

    new TColor(MicroCvdGreenExtra1, 221. / 255, 255. / 255, 10. / 255); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
}

std::vector<int> Palette::generateAndSet(Type type,
                                         uint16_t contours)
{
    std::vector<double> stops;
    std::vector<double> red;
    std::vector<double> green;
    std::vector<double> blue;
    switch (type) {
    case Gray:
        stops.push_back(0.00); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        stops.push_back(0.34); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        stops.push_back(0.61); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        stops.push_back(0.84); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        stops.push_back(1.00); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        red.push_back(1.00);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        red.push_back(0.84);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        red.push_back(0.61);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        red.push_back(0.34);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        red.push_back(0.00);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        green.push_back(1.00); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        green.push_back(0.84); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        green.push_back(0.61); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        green.push_back(0.34); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        green.push_back(0.00); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        blue.push_back(1.00);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        blue.push_back(0.84);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        blue.push_back(0.61);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        blue.push_back(0.34);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        blue.push_back(0.00);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        break;
    case Blue:
        stops.push_back(0.000); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        stops.push_back(0.100); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        stops.push_back(0.700); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        stops.push_back(1.000); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        red.push_back(1.000);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        red.push_back(1.000);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        red.push_back(0.240);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        red.push_back(0.240);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        green.push_back(1.000); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        green.push_back(1.000); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        green.push_back(0.476); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        green.push_back(0.476); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        blue.push_back(1.000);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        blue.push_back(1.000);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        blue.push_back(0.760);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        blue.push_back(0.760);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        break;
    case Green:
        stops.push_back(0.000); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        stops.push_back(0.100); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        stops.push_back(0.700); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        stops.push_back(1.000); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        red.push_back(1.000);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        red.push_back(1.000);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        red.push_back(0.476);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        red.push_back(0.476);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        green.push_back(1.000); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        green.push_back(1.000); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        green.push_back(0.760); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        green.push_back(0.760); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        blue.push_back(1.000);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        blue.push_back(1.000);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        blue.push_back(0.476);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        blue.push_back(0.476);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        break;
    case GreenPurple:
        stops.push_back(0.000); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        stops.push_back(0.500); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        stops.push_back(1.000); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        red.push_back(0.476);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        red.push_back(1.000);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        red.push_back(0.476);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        green.push_back(0.476); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        green.push_back(1.000); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        green.push_back(0.760); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        blue.push_back(0.760);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        blue.push_back(1.000);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        blue.push_back(0.476);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        break;
    case Purple:
        stops.push_back(0.000); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        stops.push_back(0.100); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        stops.push_back(0.700); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        stops.push_back(1.000); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        red.push_back(1.000);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        red.push_back(1.000);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        red.push_back(0.476);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        red.push_back(0.476);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        green.push_back(1.000); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        green.push_back(1.000); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        green.push_back(0.476); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        green.push_back(0.476); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        blue.push_back(1.000);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        blue.push_back(1.000);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        blue.push_back(0.760);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        blue.push_back(0.760);  // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        break;
    }

    const int ref = TColor::CreateGradientColorTable(stops.size(),
                                                     stops.data(),
                                                     red.data(),
                                                     green.data(),
                                                     blue.data(),
                                                     contours);
    gStyle->SetNumberContours(contours);

    std::vector<int> colors;
    colors.reserve(contours);
    for (size_t i{}; i < contours; i++) {
        colors.emplace_back(ref + i);
    }
    return colors;
}

} // namespace TNAnalysis
