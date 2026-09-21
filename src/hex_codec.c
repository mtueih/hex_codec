#include "mtueih/hex_codec.h"

#include <stdlib.h>
#include <string.h>

/* 编码一串字节流为一个十六进制字符串。 */
size_t hex_encode(
	const uint8_t *const data, const size_t data_len,
	char *const out_buf, const size_t out_buf_len,
	const hex_flag_t flag)
{
	if (!data || !data_len)
	{
		return 0;
	}

	if (!out_buf || !out_buf_len)
	{
		return data_len * 2;
	}

	static const char table_lower[] = "0123456789abcdef";
	static const char table_upper[] = "0123456789ABCDEF";
	const char *const table = (flag & HEX_FLAG_UPPER) ? table_upper : table_lower;

	size_t out_count = 0;
	for (size_t i = 0; i < data_len && out_count + 1 < out_buf_len; ++i)
	{
		out_buf[out_count++] = table[(data[i] >> 4) & 0x0f];
		out_buf[out_count++] = table[data[i] & 0x0f];
	}

	out_buf[out_count] = '\0';
	return out_count;
}

/* 解码一个十六进制字符串。 */
size_t hex_decode(
	const char *const hex, size_t hex_len,
	uint8_t *const out_buf, const size_t out_buf_len,
	const hex_flag_t flag)
{
	if (!hex || !hex[0])
	{
		return 0;
	}

	if (!hex_len)
		hex_len = strlen(hex);

	size_t out_count = 0;
	uint8_t byte;

	for (size_t i = 0; i < hex_len; ++i)
	{
		if (hex[i] >= '0' && hex[i] <= '9')
		{
			byte = hex[i] - '0';
		}
		else if (!(flag & HEX_FLAG_LOWER) && hex[i] >= 'A' && hex[i] <= 'F')
		{
			byte = hex[i] - 'A' + 10;
		}
		else if (!(flag & HEX_FLAG_UPPER) && hex[i] >= 'a' && hex[i] <= 'f')
		{
			byte = hex[i] - 'a' + 10;
		}
		else
		{ /* 非法字符处理 */
			if (flag & HEX_FLAG_STRICT)
			{
				return 0;
			}
			else
			{
				continue;
			}
		}

		if (out_buf_len)
		{
			if (out_count / 2 < out_buf_len)
			{
				if (out_buf)
				{
					if (out_count % 2 == 0)
					{
						out_buf[out_count / 2] = byte << 4;
					}
					else
					{
						out_buf[out_count / 2] |= byte;
					}
				}
			}
			else
			{
				break;
			}
		}
		++out_count;
	}

	return out_count / 2;
}
