#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<time.h>
#include<stdlib.h>

//现实时间用结构体
struct tim
{
	int tm_year;
	int tm_mon;
	int tm_mday;
	int tm_hour;
	int tm_min;
	int tm_sec;
};
int main()
{
	int mouth1 = 0;
	int b = 0;
	int c = 1;
	//onemouthtime是保持月份计算相关while运行的
	int onemouthtime = 1;

	long long newtime = 0;
	int nowyear = 1970;
	time_t new_time = 0;
	//用于算公历自1970过去多少天
	int howday = 0;
	//这个是标注时间（本初子午线）
	float iUTC = 16;
	int UTC = 16;
	int woche = 0;
	//这里定义一些月日时分秒   
	int mouth = 1;
	int tag = 0;
	int stunde = 0;
	int minute = 0;
	int sekunde = 0;
	//下方为选择功能
	int option = 0;
	printf("输入整数以选择\n1：获取当前十三月历时间\n2：输入公历时间→十三月历时间\n3：输入十三月历时间→公历时间\n");
	for (int j = 0; option > 3 || option < 1; j++)
	{
		scanf_s("%d", &option);
		if (option > 3 || option < 1)
		{
			printf("请输入整数1或2或3\n");
		}
	}
	switch (option)
	{
	case 1: {
		//下方获得公历时间
			//获取当前时间
		time_t nowtime = time(NULL);
		//printf("自公历计算开始经过：%lld秒\n\n", nowtime);
		//下方数字是公历一月份秒数，用于换时差
		newtime = nowtime - 2678400;
		break;
	}
	case 2: {
		printf("请依次输入需要转化的公历的年（1970往后），月，日，时，分，秒");
		//确认输入的公历信息是否合法
		int c = 1;
		while (c > 0)
		{
			c = 0;
			scanf("%d %d %d %d %d %d", &nowyear, &mouth, &tag, &stunde, &minute, &sekunde);
			if ((nowyear % 4 == 0 && nowyear % 100 != 0) || (nowyear % 400 == 0))//闰年讨论
			{
				if ((mouth == 1 || mouth == 3 || mouth == 5 || mouth == 7 || mouth == 8 || mouth == 10 || mouth == 12) && !(1 <= tag && tag <= 31))
				{
					printf("1，3，5，7，8，10，12月的日期应该控制在[1，31]");
					c++;
				}
				if ((mouth == 4 || mouth == 6 || mouth == 9 || mouth == 11) && !(1 <= tag && tag <= 30))
				{
					printf("4，6，9，11月的日期应该控制在[1，30]");
					c++;
				}
				if (!(1 <= mouth && mouth <= 12))
				{
					printf("月份应该控制在[1，12]");
					c++;
				}
				if (mouth == 2 && !(1 <= tag && tag <= 29))
				{
					printf("2月的日期应该控制在[1，29]");
					c++;
				}
				if (nowyear < 1970)
				{
					printf("年份应在1970后");
					c++;
				}
				if (!(0 <= stunde && stunde <= 23) || !(0 <= minute && minute <= 59) || !(0 <= sekunde && sekunde <= 59))
				{
					printf("一天内时间分别应该范围为：时[0，23],分[0，59],秒[0，59]");
					c++;
				}

			}
			else
			{

				if ((mouth == 1 || mouth == 3 || mouth == 5 || mouth == 7 || mouth == 8 || mouth == 10 || mouth == 12) && !(1 <= tag && tag <= 30))
				{
					printf("1，3，5，7，8，10，12月的日期应该控制在[1，31]");
					c++;
				}
				if ((mouth == 4 || mouth == 6 || mouth == 9 || mouth == 11) && !(1 <= tag && tag <= 30))
				{
					printf("4，6，9，11月的日期应该控制在[1，30]");
					c++;
				}
				if (!(1 <= mouth && mouth <= 12))
				{
					printf("月份应该控制在[1，12]");
					c++;
				}
				if (mouth == 2 && !(1 <= tag && tag <= 28))
				{
					printf("2月的日期应该控制在[1，28]");
					c++;

				}
				if (nowyear < 1970)
				{
					printf("年份应在1970后");
					c++;
				}
				if (!(0 <= stunde && stunde <= 23) || !(0 <= minute && minute <= 59) || !(0 <= sekunde && sekunde <= 59))
				{
					printf("一天内时间分别应该范围为：时[0，23],分[0，59],秒[0，59]");
					c++;
				}

			}
			struct tm tm_a = { 0 };
			{
				tm_a.tm_year = nowyear - 1900;
				tm_a.tm_mon = mouth - 1;
				tm_a.tm_mday = tag;
				tm_a.tm_hour = stunde;
				tm_a.tm_min = minute;
				tm_a.tm_sec = sekunde;
			};
			_tzset();
			new_time = mktime(&tm_a);
			newtime = new_time - 2678400;
			nowyear = 1970;
			mouth = 1;
			tag = 1;
			stunde = 0;
			minute = 0;
			sekunde = 0;		
		}
		break;
	}
		//sssssssssss
	case 3: {
		printf("请依次输入需要转化的十三月历的年（1970往后），月，日，时，分，秒(注：都要为整数)");
		//下述为判断输入13月历信息是否合法
		int d = 1;
		while (d > 0)
		{
			d = 0;
			scanf("%d %d %d %d %d %d", &nowyear, &mouth, &tag, &stunde, &minute, &sekunde);

			if (nowyear % 4 == 0 && nowyear % 128 != 0)//闰年讨论
			{
				if ((mouth == 1 || mouth == 13) && !(1 <= tag && tag <= 29))
				{
					printf("‘闰年的1月’和‘13月份’的日期应该控制在[1，29]");
					d++;
				}
				if (!(1 <= tag && tag <= 28))
				{
					printf("除‘闰年的1月’和‘13月份’，其他月份的日期应该控制在[1，28]");
					d++;
				}
				if (!(1 <= mouth && mouth <= 13))
				{
					printf("月份应该控制在[1，13]");
					d++;
				}
				if (nowyear < 1970)
				{
					printf("年份应在1970后");
					d++;
				}
				if (!(0 <= stunde && stunde <= 23) || !(0 <= minute && minute <= 59) || !(0 <= sekunde && sekunde <= 59))
				{
					printf("一天内时间分别应该范围为：时[0，23],分[0，59],秒[0，59]");
					d++;
				}
			}
			else
			{
				if (mouth == 13 && !(1 <= tag && tag <= 29))
				{
					printf("‘13月份’的日期应该控制在[1，29]");
					d++;
				}
				if (mouth!=13&&!(1 <= tag && tag <= 28))
				{
					printf("除‘闰年的1月’和‘13月份’，其他月份的日期应该控制在[1，28]");
					d++;
				}
				if (!(1 <= mouth && mouth <= 13))
				{
					printf("月份应该控制在[1，13]");
					d++;
				}
				if (nowyear < 1970)
				{
					printf("年份应在1970后");
					d++;
				}
				if (!(0 <= stunde && stunde <= 23) || !(0 <= minute && minute <= 59) || !(0 <= sekunde && sekunde <= 59))
				{
					printf("一天内时间分别应该范围为：时[0，23],分[0，59],秒[0，59]");
					d++;
				}
			}
		}
		if (mouth=13)
		{
			mouth1 = mouth;
		}
		int allyeartime = 1;
		long long dastime = 0;
		//年份秒数求和
		while (allyeartime)
		{
			//这里用来识别闰年平年时间秒数
			if (nowyear % 4 == 0 && nowyear % 128 != 0)
			{
				dastime = 31622400;
			}
			else
			{
				dastime = 31536000;
			}
			//下方是每次循环计算减少年的秒数
			if (nowyear > 1970)
			{
				newtime = newtime + dastime;
				nowyear--;
			}
			else
			{
				allyeartime = 0;
			}
		}
		//月份秒数求和
		int allmouthtime = 1;
		while (allmouthtime)
		{
			//这里用来识别闰年平年时间秒数
			if (nowyear % 4 == 0 && nowyear % 128 != 0)
			{
				if (mouth == 1)
				{
					dastime = 2505600;
				}
				else if (mouth == 13)
				{
					dastime = 2505600;
				}
				else
				{
					dastime = 2419200;
				}
			}
			else if (mouth == 13)
			{
				dastime = 2505600;
			}
			else
			{
				dastime = 2419200;
			}
			//下方是每次循环计算减少月的秒数
			if (mouth > 1)
			{
				newtime = newtime + dastime;
				mouth--;
			}
			else
			{
				allmouthtime = 0;
			}
		}
		//日秒数求和
		newtime = newtime + (86400 * (tag - 1));
		printf("日后%lld\n", newtime);
		//一天内时间求和
		newtime = newtime + (stunde * 3600) + (minute * 60) + (sekunde);
		//该部分计算1970一月份时差为+时间
		printf("秒后%lld\n", newtime);
		newtime = newtime + 2678400;
		printf("公历秒数：%lld\n", newtime);
		//经过天数
		howday = newtime / 86400;
		nowyear = 1970;
		mouth = 1;
		tag = 1;
		stunde = 0;
		minute = 0;
		sekunde = 0;
		break;
	}
	}
		  for (int i = 0; iUTC > 12 || iUTC < -12; i++)
		  {
			  printf("注意，该时间为以UTC为标准时区，如需调整时区请输入时区对应调整，注意事项，功能一是读取标准时区（例如你的时区为2，那么需要输入2，否则得到的是0时区时间），功能二：以自己当前位置为标准（例如：你当地时区为2，则输入0时区会时间-2小时）,功能三是输入和输出皆标准时区\n注：输入13去查表\n\n");
			  //以下用于修正时间
			  printf("输入-12到12的时区数用于修正\n");
			  for (int k = 0; b != -1; k++)
			  {
				  scanf("%f", &iUTC);
				  if (iUTC == 1 || iUTC == 2 || iUTC == 3 || iUTC == 4 || iUTC == 5 || iUTC == 6 || iUTC == 7 || iUTC == 8 || iUTC == 9 || iUTC == 10 || iUTC == 11 || iUTC == 12 || UTC == -1 || iUTC == -2 || iUTC == -3 || iUTC == -4 || iUTC == -5 || iUTC == -6 || iUTC == -7 || iUTC == -8 || iUTC == -9 || iUTC == -10 || iUTC == -11 || iUTC == -12 || iUTC == 3.5 || iUTC == 6.5 || iUTC == 0)
				  {
					  b = -1;
				  }
				  else if (iUTC == 13)
				  {
					  printf("UTC 0:英国、里斯本、托尔斯港、伦敦、都柏林、爱丁堡\nUTC-1佛得角、亚速尔群岛\nUTC-2南乔治亚岛、费尔南多-迪诺罗尼亚岛\nUTC-3巴西、圣地亚哥、萨尔瓦多、巴西利亚、乌拉圭、阿根廷、苏里南\nUTC 3.5伊朗标准时间、德黑兰、马什哈德\nUTC -4委内瑞拉、玻利维亚、巴拉圭、智利\nUTC-5东部时间(美国和加拿大)、哥伦比亚、多伦多、厄瓜多尔、秘鲁、古巴、纽约、汉密尔顿、圣地亚哥\nUTC 5.5印度、孟买、新德里、班加罗尔、加尔各答\nUTC-6美国和加拿大中部时间、墨西哥城、蒙特雷、芝加哥、休斯顿、新奥尔良、孟菲斯\nUTC-7山地时间、亚利桑那、马萨特兰、凤凰城、盐湖城、丹佛、埃德蒙顿\nUTC-8太平洋时间、洛杉矶、旧金山、温哥华、西雅图、拉斯维加斯\nUTC-9阿拉斯加\nUTC-10夏威夷\nUTC-11萨摩亚、纽埃岛\nUTC-12国际日期变更线以西\nUTC 1欧洲中部、西非、中非西部、德国、爱尔兰、法国、阿姆斯特丹、意大利、柏林、罗马、西班牙、布拉格、贝尔格莱德、布鲁塞尔、巴黎、马德里、 突尼斯、加蓬、摩洛哥\nUTC 2欧洲东部、非洲中部、土耳其、以色列、南非、伊斯坦布尔、开罗、雅典、大马士革\nUTC 3非洲东部、俄罗斯、巴格达、科威特、莫斯科、圣彼得堡\nUTC 4阿布扎比、第比利斯、迪拜、毛里求斯、路易港\nUTC 5巴基斯坦、土库曼斯坦、马尔代夫、乌兹别克斯坦、亚美比亚、塔吉克斯坦\nUTC 6新西伯利亚、吉尔吉斯斯坦、孟加拉国、不丹\nUTC 7泰国、曼谷、河内、雅加达\nUTC 8馬來西亞、菲律賓、新加坡、中國:上海、臺灣、成都、澳門、香港\nUTC 9日本、韩国、东京、首尔、札幌、大阪、东帝汶\nUTC 10澳大利亚、海参崴、关岛、堪培拉、墨尔本、悉尼、巴布亚新几内亚\nUTC 11所罗门群岛、库页岛\nUTC 12新西兰、奥克兰、惠灵顿、斐济、新西兰、瑙鲁\n");
				  }
				  else
				  {
					  printf("输入时区不合法\n");
				  }
			  }


		  }
		  UTC = (int)(iUTC * 2);
		  if (UTC > 0)
		  {
			  int aaa = (3600 * UTC) / 2;
			  newtime = newtime + aaa;
		  }
		  else
		  {
			  int bbb = (3600 * UTC) / 2;
			  newtime = newtime - bbb;
		  }



		  //获取秒数已完成，下面部分正式开始运算和打印
		  printf("自十三月历计算开始经过多少时间%lld：\n\n", newtime);
		  //下方是定义一年秒数
		  int oneyeartime = 1;
		  long long thistime = 0;
		  //下方while作用为计算出当前年份和今年过去多少秒
		  while (oneyeartime)
		  {
			  if (option == 3)//功能三需要解得公历
			  {
				  //这里用来识别闰年平年时间秒数
				  if ((nowyear % 4 == 0 && nowyear % 100 != 0) || (nowyear % 400 == 0))
				  {
					  thistime = 31622400;
				  }
				  else
				  {
					  thistime = 31536000;
				  }
				  //下方是每次循环计算减少年的秒数
				  if (newtime >= thistime)
				  {
					  newtime = newtime - thistime;
					  nowyear++;
				  }
				  else
				  {
					  oneyeartime = 0;
				  }
				  printf("年份%d，秒数%lld\n", nowyear, newtime);
			  }
			  else//功能一和二需解得十三月历
			  {
				  //这里用来识别闰年平年时间秒数
				  if (nowyear % 4 == 0 && nowyear % 128 != 0)
				  {
					  thistime = 31622400;
				  }
				  else
				  {
					  thistime = 31536000;
				  }
				  //下方是每次循环计算减少年的秒数
				  if (newtime >= thistime)
				  {
					  newtime = newtime - thistime;
					  nowyear++;
				  }
				  else
				  {
					  oneyeartime = 0;
				  }
			  }

		  }
		  printf("年份为：%d\n", nowyear);

		  if (option == 1 || option == 2)//输出十三月历
		  {
			  //下面是计算月份

			  while (onemouthtime)
			  {
				  //这里用来识别闰年平年时间秒数 
				  if (nowyear % 4 == 0 && nowyear % 128 != 0)
				  {
					  if (mouth == 1)
					  {
						  thistime = 2505600;
					  }
					  else
					  {
						  thistime = 2419200;
					  }
				  }
				  else
				  {
					  thistime = 2419200;
				  }
				  //下方是每次循环计算减少年的秒数
				  if (newtime > thistime)
				  {
					  newtime = newtime - thistime;
					  mouth++;
				  }
				  else
				  {
					  onemouthtime = 0;
				  }

			  }
			  //下面是日以内基本运算
			  tag = (newtime / 86400) + 1;
			  newtime = newtime % 86400;
			  //此处用于计算星期，其实就是日期的mod7
			  woche = tag % 7;
			  if (mouth == 1 && tag == 29)
			  {
				  printf("今天是修正日\n");
			  }
			  else if (mouth == 14 && tag == 1)
			  {
				  printf("今天是第零日\n");
			  }
			  else
			  {
				  //这里什么都没有
			  }
		  }
		  else//输出公历部分，即功能三
		  {
			  //计算月份
			  while (onemouthtime)
			  {
				  printf("月份%d,剩余时间%lld\n",mouth,newtime);
				  if (mouth == 1 || mouth == 3 || mouth == 5 || mouth == 7 || mouth == 8 || mouth == 10 || mouth == 12)
				  {
					  thistime = 2678400;
				  }
				  else if (mouth == 2 && !((nowyear % 4 == 0 && nowyear % 100 != 0) || (nowyear % 400 == 0)))
				  {
					  thistime = 2419200;
				  }
				  else if (mouth == 2 && ((nowyear % 4 == 0 && nowyear % 100 != 0) || (nowyear % 400 == 0)))
				  {
					  thistime = 2505600;
				  }
				  else
				  {
					  thistime = 2592000;
				  }
				  if (newtime > thistime)
				  {
					  newtime = newtime - thistime;
					  mouth++;
				  }
				  else
				  {
					  onemouthtime = 0;
				  }
				  printf("月份 % d，秒数 % lld\n", mouth, newtime);
			  }
			  
			  //下面是日以内基本运算
			  int onetagtime = 1;
			  while (onetagtime)
			  {
				  printf("天数%d,剩余时间%lld\n", tag, newtime);
				  if (option == 3)//功能三需要解得公历
				  {
					  thistime = 86400;
					  //下方是每次循环计算减少年的秒数
					  if (newtime >= thistime)
					  {
						  newtime = newtime - thistime;
						  tag++; 
					  }
					  else
					  {
						  onetagtime = 0;
					  }
				  }
				 
				  //计算星期数
				  woche = (howday + 4) % 7;
			  }
			  
		  }
		  if (mouth1==13)
		  {
			  tag = tag - 1;
		  }
		  //输出星期数
		  printf("月份：%d\n", mouth);
		  printf("日：%d \n", tag);
		  printf("星期：");
		  switch (woche)
		  {
		  case 0:
		  {
			  printf("星期日\n");
			  break;
		  }
		  case 1:
		  {
			  printf("星期一\n");
			  break;
		  }
		  case 2:
		  {
			  printf("星期二\n");
			  break;
		  }
		  case 3:
		  {
			  printf("星期三\n");
			  break;
		  }
		  case 4:
		  {
			  printf("星期四\n");
			  break;
		  }
		  case 5:
		  {
			  printf("星期五\n");
			  break;
		  }
		  case 6:
		  {
			  printf("星期六\n");
			  break;
		  }
		  }
		  stunde = newtime / 3600;
		  newtime = newtime % 3600;
		  printf("时：%d \n", stunde);
		  minute = newtime / 60;
		  newtime = newtime % 60;
		  printf("分：%d \n秒：%lld\n", minute, newtime);
		  //完工分界线
		  return 0;
	}
