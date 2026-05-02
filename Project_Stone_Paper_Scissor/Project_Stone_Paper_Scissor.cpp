// Project_Stone_Paper_Scissor.cpp : This file contains the 'main' function. Program execution begins and ends there.
//برنامج لعبة حجرة ورقة مقص

#include<iostream>
#include<cstdlib>//علشان مكتبتي rand & srand
#include<ctime>//علشان مكتبة time
#include<string>
using namespace std;
//لعرض الرسالة اي ان يختار المستخدم رقم والرقم يعبر عن شيء
enum en_game_choice{stone =1 , paper =2 ,scissors =3};
enum en_winner{player1 = 1 ,computer = 2 ,draw = 3};
//تعريف عناصر من نفس النوع علشان الجولة الواحدة
struct st_round_info{
	short round_number = 0;
	en_game_choice player1_choice;
	en_game_choice computer2_choice;
	en_winner winner;
	string winner_name;
};
//تعريف عناصر من نفس النوع علشان ناتج الجولات كامل في اللعبة
struct st_game_results{
	short game_rounds = 0;
	short player1_win_times = 0;
	short computer2_win_times = 0;
	short draw_times = 0;
	en_winner game_winner;
	string winner_name = " ";
};
//دالة تعمل على مسح الشاشة في حالة اراد المستخدم اللعب مرة اخرى
void reset_screen(){
	system("cls");
	system("color 0F");
}
//لتوليد ارقام عشوائية ضمن نطاق
int random_number(int from , int to){
	int rand_num;
	rand_num = rand() % (to - from + 1) + from;
	return rand_num;
}
//دالة من نوع انم علشان يحول الرقم الذي يدخله المستخدم لكلمة...
en_game_choice read_player1_choice(){
	short choice = 1;
	do {
		cout << "\nyour choice : [1]:stone , [2]:paper , [3]:scissors ? ";
		cin >> choice;
	} while (choice < 1 || choice > 3);
	return (en_game_choice)choice;
}
//دالة من نوع انم علشان يحول الرقم الذي تولده دالة الراند للرقم المعرف به كلمات الانم
en_game_choice get_computer_choice() {
	return (en_game_choice)random_number(1,3);
}
//دالة من نوع انم علشان تفحص لي من الفائز وترجعه لي كإنم
en_winner  who_won_the_round(st_round_info round_info) {
	if(round_info.player1_choice == round_info.computer2_choice){
		return en_winner::draw;
	}
	switch(round_info.player1_choice){
	case en_game_choice::stone:
		if (round_info.computer2_choice ==en_game_choice::paper) {
			return en_winner::computer;
	}
		break;
	case en_game_choice::paper:
 		if (round_info.computer2_choice == en_game_choice::scissors) {
			return en_winner::computer;
		}
		break;
	case en_game_choice::scissors:
		if (round_info.computer2_choice == en_game_choice::stone) {
			return en_winner::computer;
		}
		break;
	}
	return en_winner::player1;
}
//لطباعة اسم الفائز بإستخدام مصفوفة نصوص لكي يتم طباعته كنص وليس كرقم الانم
string winner_name(en_winner winner){
	string arr_winner_name[3] = { "player1","computer","no winner (draw)" };
	return arr_winner_name[winner - 1];
}
//لطباعة خيار المستخدم والجهاز بإستخدام مصفوفة نصوص لكي يتم طباعته كنص وليس كرقم الانم
string choice_name(en_game_choice choice) {
	string arr_game_choice[3] = { "stone","paper","scissors" };
	return arr_game_choice[choice - 1];
}
//دالة لتلوين الشاشة
void set_winner_screen_color(en_winner winner){
	switch(winner){
	case en_winner::player1:
		system("color 2F");
		break;
	case en_winner::computer:
		system("color 4F");
		cout << "\a";
		break;
	default:
		system("color 6F");
		break;
	}
}
//لطباعة المتغير الذي من نوع struct للجولة الواحدة
void print_round_results(st_round_info round_info){
	    cout << "\n-----------------Round [" << round_info.round_number << "]---------------------------------\n";
		cout << "player1 choice : " << choice_name(round_info.player1_choice) << endl;
		cout << "computer choice : " << choice_name(round_info.computer2_choice) << endl;
		cout << "round winner : " << round_info.winner_name << endl;
		cout << "----------------------------------------------------------------------------------------------\n";
		set_winner_screen_color(round_info.winner);
}
//دالة تطلع لي الناتج من الفائز في اللعبة كامل 
en_winner who_won_the_game(short player1_win_times,short computer_win_times){
	if (player1_win_times > computer_win_times)
		return en_winner::player1;

	else if (player1_win_times < computer_win_times)
		return en_winner::computer;
	else
		return en_winner::draw;

}
//تعبية الكائن حق النتيجة النهائية
st_game_results fill_game_results(int game_rounds,short player1_win_times,short computer_win_times,short draw_times ){
	st_game_results game_results;
	game_results.game_rounds = game_rounds;
	game_results.player1_win_times = player1_win_times;
	game_results.computer2_win_times = computer_win_times;
	game_results.draw_times = draw_times;
	game_results.game_winner = who_won_the_game(player1_win_times, computer_win_times);
	game_results.winner_name = winner_name(game_results.game_winner);
	return game_results;
}
//الدالة التي ترتب وتجمع بين كل الدوال وتجعل البرنامج يتنفذ حسب عدد الجولات المدخل
st_game_results play_game(short how_many_rounds){
	st_round_info round_info;
short player1_win_times = 0, computer2_win_times = 0, draw_times = 0;
for (short game_round = 1;game_round <= how_many_rounds;game_round++) {
	cout << "\nRound [" << game_round << "] begins : \n";
	round_info.round_number = game_round;
	round_info.player1_choice = read_player1_choice();
	round_info.computer2_choice = get_computer_choice();
	round_info.winner = who_won_the_round(round_info);
	round_info.winner_name = winner_name(round_info.winner);
	if (round_info.winner == en_winner::player1)
		player1_win_times++;
	else if (round_info.winner == en_winner::computer)
		computer2_win_times++;
	else
		draw_times++;

	print_round_results(round_info);
}
return fill_game_results(how_many_rounds,player1_win_times, computer2_win_times, draw_times);
}
//دالة تسأل المستخدم كم مرة ( جولة ) تريد تلعب
short read_how_many_rounds() {
	short game_rounds = 1;
	do {
		cout << "How many rounds 1 to 10 ? \n";
		cin >> game_rounds;
	} while (game_rounds <= 0 || game_rounds > 11);
	return game_rounds;
}
// دالة لتنسيق المسافات
string tabs(short number_of_tabs){
	string t = " ";
	for (int i = 1;i < number_of_tabs;i++) {
		t = t + "\t";
		cout << t ;
	}
	return t;
}
// لطباعة الإطار
void show_game_over_screen() {
	cout << tabs(2) << "------------------------------------------------------------------------------\n";
	cout << tabs(2) << "\n                                           *** G a m e  O v e r ***                          \n";
	cout << tabs(2) << "------------------------------------------------------------------------------\n";
}
//لطباعة نتيجة اللعبة
void show_final_game_results(st_game_results game_results){
	cout << tabs(2) << "----------------------------------[Game Results]------------------------------\n\n";
	cout << tabs(2) << "game rounds              : " << game_results.game_rounds << endl;
	cout << tabs(2) << "player 1 won times       : " << game_results.player1_win_times << endl;
	cout << tabs(2) << "computer won times       : " << game_results.computer2_win_times << endl;
	cout << tabs(2) << "draw times               : " << game_results.draw_times << endl;
	cout << tabs(2) << "final winner             : " << game_results.winner_name << endl;
	cout << tabs(2) << "------------------------------------------------------------------------------ \n\n";
	set_winner_screen_color(game_results.game_winner);
}
//لترتيب البرنامج وسؤاله هل يريد الإستمرار في اللعب من جديد ام لا
void start_game() {
	char play_again = 'Y';
	do {
		reset_screen();
		st_game_results game_results = play_game(read_how_many_rounds());
		show_game_over_screen();
		show_final_game_results(game_results);
		cout << endl << tabs(3) << "Do you want to continue playing ? please press (Y) to continue or (N) to quit \n";
		cin >> play_again;
	} while (play_again =='Y'|| play_again =='y');
}
int main(){
	//لتوليد قيم كل مرة يتننفذ بها دالة الراندوم
	srand((unsigned)time(0));
	start_game();
}
//تم بحمد الله
 