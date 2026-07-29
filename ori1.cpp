//双色球模拟
#define RED(X)   "\033[31m" << X << "\033[0m"
#define GREEN(X) "\033[32m" << X << "\033[0m"
#include <iostream>
#include <random>
#include <vector>
#include <limits>
using namespace std;
//生成随机数，提供双色球的数字
random_device rd;
mt19937 gen(rd());
int random_int(int min, int max) {
	uniform_int_distribution<int> dist_int(min, max);
	return dist_int(gen);
}
//关于用户输入的函数
void userInputRed(int& number, vector<int> &redInput) {
	while (true) {
		cin >> number;
		if (cin.fail() || number > 33 || number < 1) {
			cout << "您的输入不满足对红球数字的要求，请重新输入：";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			continue;
		}
		bool check=1;
		for (int inside : redInput) {
			if (inside==number) {
				cout << "输入的这个数字与之前的红球数字相同，请重新输入：";
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				check = 0;
			}
		}
		if (check == 0) {
			continue;
		}
		else {
			redInput.push_back(number);
			break;
		}
	}
}
void userInputBlue(int& number) {
	while (true) {
		cin >> number;
		if (cin.fail() || number > 16 || number < 1) {
			cout << "您的输入不满足对蓝球数字的要求，请重输：";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
		else
			break;
	}
}
//定义红色球的类
class redBall {
private:
	int number;
public:
	void createNum(const vector<redBall>& others) {
		while (true) {
			bool test = false;
			number = random_int(1, 33);
			for (const redBall& ball : others) {
				if (number == ball.number) {
					number = random_int(1, 33);
					test = true;
				}
			}
			if (test == false) break;
		}
	}
	int show() {
		return number;
	}
};
int main() {
	//先由用户完成球的选择
	int red[6], blue; vector<int> redInput;
	cout << RED("输入您选择的红球之数字。\n");
	for (int i = 0; i < 6; i++) {
		cout << "第" << i + 1 << "个:";
		userInputRed(red[i],redInput);
	}
	cout << "\033[1;34m输入您选择的蓝球之数字："; 
	userInputBlue(blue);
	//待用户选球完成后，开始抽球。
	vector<redBall> group;
	redBall b[6];
	int blueBall = random_int(1, 16);
	for (int i = 0; i < 6; i++) {
		b[i].createNum(group);
		group.push_back(b[i]);
	}
	//进行命中分析
	bool B; int R = 0; vector<int> Hit;
	//蓝球命中分析
	if (blue == blueBall) B = 1;
	else B = 0;
	//红球命中分析
	for (int i = 0; i < 6; i++) {
		for (int j = 0; j < 6; j++) {
			if (red[i] == b[j].show()) {
				Hit.push_back(red[i]);
			}
		}
	}
	//根据命中分析决定奖项
	cout << "\n您的奖级是：";
	if (R == 6 && B == 1) cout << "\033[1;33m一等奖。";
	else if (R == 6 && B == 0) cout << "二等奖";
	else if (R == 5 && B == 1) cout << "三等奖";
	else if ((R == 5 && B == 0) || (R == 4 && B == 1)) cout << "四等奖";
	else if ((R == 4 && B == 0) || (R == 3 && B == 1)) cout << "五等奖";
	else if ((R == 2 && B == 1) || (R == 1 && B == 1) || (R == 0 && B == 1)) cout << "六等奖";
	else cout << "未中奖";
	cout << "\n具体命中情况：\n" << "命中的红球之标号：";
	if (Hit.empty()) {
		cout << "未命中红球；";
	}
	else {
		for (int i : Hit) cout << i << '\t';
	}
	cout << "\n您选择的蓝球";
	if (B == 1) cout << "成功命中。"; else cout << "未能命中。";
	while (1)
		cin.get();
}