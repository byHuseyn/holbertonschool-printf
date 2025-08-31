#include "main.h"

/**
 * _printf - simplified printf implementation
 * @format: format string
 * Return: number of characters printed
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i = 0, count = 0;
	char *str;

	if (!format)
		return (-1);

	va_start(args, format);

	while (format[i])
	{
		if (format[i] == '%')
		{
			i++;
			if (!format[i])
				return (-1);
			if (format[i] == 'c')
				count += _putchar(va_arg(args, int));
			else if (format[i] == 's')
			{
				str = va_arg(args, char *);
				if (!str)
					str = "(null)";
				while (*str)
					count =+ _putchar(*str++);
			}
			else if (format[i] == '%')
				count += _putchar('%');
			else if (format[i] == 'd' || format[i] == 'i')
			{
				int n = va_arg(args, int);
				unsigned int num;

				if (n < 0)
				{
					count += _putchar('-');
					num = -n;
				}
				else
					num = n;

				if (num / 10)
				{
					char buf[12];
					int j = 0;
					while (num)
					{
						buf[j++] = (num % 10) + '0';
						num /= 10;
					}
					while (j--)
						count += _putchar(buf[j]);
				}
				else
					count += _putchar(num + '0');
			}
			else
			{
				count += _putchar('%');
				count += _putchar(format[i]);
			}
		}
		else
			count += _putchar(format[i]);
		i++;
	}

	va_end(args);
	return (count);
}
