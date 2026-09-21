#ifndef HEX_CODEC_H
#define HEX_CODEC_H

#include <stdint.h>

#ifdef __cplusplus
namespace mtueih
{
	extern "C"
	{
#endif

		/* 用于控制 Hex 编解码行为的标志位。 */
		typedef enum
		{
			HEX_FLAG_NONE = 0,			/* 遵循默认行为（小写输出，宽松输入。） */
			HEX_FLAG_UPPER = (1 << 0),	/* 输出用大写；输入仅接受大写。 */
			HEX_FLAG_LOWER = (1 << 1),	/* 输出用小写；输入仅接受小写。 */
			HEX_FLAG_STRICT = (1 << 2), /* 严格模式：输入遇非法字符立即中止。 */
		} hex_flag_t;

		/**
		 * @brief 编码一串字节流为一个十六进制字符串。
		 *
		 * @note 输出时，十六进制字母默认使用小写，可以使用 HEX_FLAG_UPPER 标志指定使用大写。
		 *
		 * @param data[in] 输入字节流指针。为空指针时返回 0。
		 * @param data_len[in] 输入字节流的长度。为 0 时返回 0。
		 * @param out_buf[out] 输出缓冲区的指针。为空指针时，不写入数据，直接返回 data * 2
		 *                     （编码后长度，不包括 '\0'）。
		 * @param out_buf_len[in] 输出缓冲区的大小（能存放 char 类型元素的个数）。
		 *						  为 0 时，不写入数据，直接返回 data * 2（编码后长度，不包括 '\0'）；
		 *						  不为 0 时，最多只写入 out_buf_len - 1 个字符（保证尾部写入一个 '\0'，
		 *						  因此准备大于等于 data * 2 + 1 长度的缓冲区，才可接收完整编码串）。
		 * @param flag[in] 用于控制编码行为的标志位。支持的标志：
		 *                 HEX_FLAG_NONE：遵循函数默认行为（十六进制字母使用小写）。
		 *                 HEX_FLAG_UPPER：指定十六进制字母使用大写。
		 *
		 * @return 实际写入的长度（不包括末尾的 '\0'）。
		 */
		size_t hex_encode(
			const uint8_t *data, size_t data_len,
			char *out_buf, size_t out_buf_len,
			hex_flag_t flag);

		/**
		 * @brief 解码一个十六进制字符串。
		 *
		 * @note 默认情况下，对输入十六进制字符串，兼容大小写（'a' - 'f' 与 'A' - 'F' 都是有效字符），
		 *       可通过 HEX_FLAG_UPPER 与 HEX_FLAG_LOWER 标志指定只允许大写或小写字母，两者不能同时使用。
		 *       跳过无效字符，可通过 HEX_FLAG_STRICT 标志指定使用严格模式，严格模式下遇到无效字符时停止。
		 *       输入字符串中，每两个有效字符，解码为一个字节，如果合法字符个数不为偶数，则最后一个孤立字符将被忽略。
		 *
		 * @warning 标志 HEX_FLAG_UPPER 与 HEX_FLAG_LOWER 同时使用会导致输入对大写和小写字母都不接受。
		 *
		 * @param hex[in] 输入十六进制字符串指针。为空指针时返回 0。
		 * @param hex_len[in] 输入十六进制字符串的长度（不包括 '\0'）。为 0 时，由函数内部执行计算（以 '\0' 为结束标志）。
		 * @param out_buf[out] 输出缓冲区的指针。为空指针时不写入数据。
		 * @param out_buf_len[in] 输出缓冲区的大小（能存放 uint8_t 类型元素的个数）。为 0 时不写入数据。
		 *                        不为 0 且 out_buf 不为空指针时，最多只写入 out_buf_len 个数据。
		 *						  不为 0 而 out_buf 为空指针时，最多只计算到 out_buf_len。
		 * @param flag[in] 用于控制解码行为的标志位。支持的标志：
		 *                 HEX_FLAG_NONE：遵循函数默认行为。
		 *                 HEX_FLAG_UPPER：指定输入仅接受大写十六进制字母。
		 *                 HEX_FLAG_LOWER：指定输入仅接受小写十六进制字母。
		 *                 HEX_FLAG_STRICT：指定遇无效字符时即停止。
		 *
		 * @return out_buf_len 为 0 时，返回解码后的长度；out_buf_len 不为 0 时，返回实际写入的长度。
		 */
		size_t hex_decode(
			const char *hex, size_t hex_len,
			uint8_t *out_buf, size_t out_buf_len,
			hex_flag_t flag);

#ifdef __cplusplus
	}
}
#endif

#endif
