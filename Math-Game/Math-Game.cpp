
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

enum enQuestionLevel {
	Ease = 1,
	Medium = 2,
	Hard = 3,
	mix = 4
};

enum enOpeationType {
	Plus = 1,
	Substract = 2,
	Multiply = 3,
	Divide = 4,
	Mix = 5
};

struct stQuestionInfo {
	short Number1;
	short Number2;
	enOpeationType OperationType;
	enQuestionLevel Questionlevel;
	short PlayerAnswer;
	short CorrectAnswer;
	bool AnswerResult = false;
};

struct stQuizzInfo {
	stQuestionInfo Questionlist[100];
	short NumberofQuestion;
	enQuestionLevel QuestionLevel;
	enOpeationType OperationTybe;
	short NumberOfCorrectAnswer;
	short NumberOfWrongAnswer;
	bool IsPass = false;
};

int RandomNumber(int from, int to)
{
	return rand() % (to - from + 1) + from;
}

short ReadHowManyQuestion()
{
	short Number;

	do {
		cout << "\nHow many question do you want to answer ? ";
		cin >> Number;
	} while (Number <= 0);

	return Number;
}

enQuestionLevel ReadQuestionLevel()
{
	short number;
	enQuestionLevel QuestionLevel;

	do {

		cout << "Enter question level [1]:Easy , [2]:Meduim , [3]:Hard , [4]:Mix ? ";
		cin >> number;

	} while (number < 1 || number>4);

	return (enQuestionLevel)number;
}

enOpeationType ReadOperationType()
{
	short number;
	enOpeationType OperationType;

	do {
		cout << "Enter Operation type [1]:Add , [2]:Sub , [3]:Mul , [4]:Div , [5]:Mix ?";
		cin >> number;
	} while (number < 1 || number>5);

	return (enOpeationType)number;
}

int SimpleCalculator(short number1, short number2, enOpeationType operationtype)
{
	switch (operationtype)
	{
	case enOpeationType::Plus:
		return number1 + number2;
	case enOpeationType::Substract:
		return number1 - number2;
	case enOpeationType::Multiply:
		return number1 * number2;
	case enOpeationType::Divide:
		return (number2 != 0) ?  (number1 / number2) : 0;
	default:
		return number1 + number2;
	}
}

stQuestionInfo GenerateQuestion(enQuestionLevel QuestionLevel, enOpeationType OperationType)
{
	stQuestionInfo Question;

	if (QuestionLevel == enQuestionLevel::mix)
	{
		QuestionLevel = (enQuestionLevel)RandomNumber(1, 3);
	}
	if (OperationType == enOpeationType::Mix)
	{
		OperationType = (enOpeationType)RandomNumber(1, 4);
	}

	Question.OperationType = OperationType;
	
	switch (QuestionLevel)
	{
	case enQuestionLevel::Ease:
		Question.Number1 = RandomNumber(1, 10);
		Question.Number2 = RandomNumber(1, 10);

		Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
		Question.Questionlevel = QuestionLevel;
		return Question;

	case enQuestionLevel::Medium:
		Question.Number1 = RandomNumber(10, 50);
		Question.Number2 = RandomNumber(10, 50);

		Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
		Question.Questionlevel = QuestionLevel;
		return Question;

	case enQuestionLevel::Hard:
		Question.Number1 = RandomNumber(50, 100);
		Question.Number2 = RandomNumber(50, 100);

		Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
		Question.Questionlevel = QuestionLevel;
		return Question;
	}
	return Question;
}

void GenerateQuizz(stQuizzInfo& Quizz)
{
	for (short Question = 0;Question < Quizz.NumberofQuestion;Question++)
	{
		Quizz.Questionlist[Question] = GenerateQuestion(Quizz.QuestionLevel, Quizz.OperationTybe);
	}
}

int ReadQuestionAnswer()
{
	int number;
	cin >> number;
	return number;
}

string GetOperationTypeSimbol(enOpeationType OperationType)
{
	switch (OperationType)
	{
	case enOpeationType::Plus:
		return "+";
	case enOpeationType::Substract:
		return "-";
	case enOpeationType::Multiply:
		return "*";
	case enOpeationType::Divide:
		return "/";
	case enOpeationType::Mix:
		return "Mix";
	}
}

void PrintTheQuestion(stQuizzInfo& Quizz, short QuestionNumber)
{
	cout << "\n";
	cout << "Question [" << QuestionNumber + 1 << "/" << Quizz.NumberofQuestion << "]\n\n";
	cout << Quizz.Questionlist[QuestionNumber].Number1 << endl;
	cout << Quizz.Questionlist[QuestionNumber].Number2 << " ";
	cout << GetOperationTypeSimbol(Quizz.Questionlist[QuestionNumber].OperationType);
	cout << "\n-------------" << endl;
}

void SetScreenColor(bool isPass)
{
	if (isPass == true)
		system("color 2F");
	else
		system("color 4F");
}

void CorrectTheQuestionAnswer(stQuizzInfo& Quizz, short QuestionNumber)
{
	if (Quizz.Questionlist[QuestionNumber].PlayerAnswer != Quizz.Questionlist[QuestionNumber].CorrectAnswer)
	{
		Quizz.Questionlist[QuestionNumber].AnswerResult = false;
		Quizz.NumberOfWrongAnswer++;

		cout << "Wrong Answer :-\n";
		cout << "The right Answer is : ";
		cout << Quizz.Questionlist[QuestionNumber].CorrectAnswer;
		cout << "\n";
	}
	else
	{
		Quizz.Questionlist[QuestionNumber].AnswerResult = true;
		Quizz.NumberOfCorrectAnswer++;

		cout << "Rigth Answer :-" << endl;
	}
	cout << endl;

	SetScreenColor(Quizz.Questionlist[QuestionNumber].AnswerResult);

}

void AskAndCorrectQuestionListAnswer(stQuizzInfo& Quizz)
{
	for (short QuestionNumber = 0;QuestionNumber < Quizz.NumberofQuestion;QuestionNumber++)
	{
		PrintTheQuestion(Quizz, QuestionNumber);

		Quizz.Questionlist[QuestionNumber].PlayerAnswer = ReadQuestionAnswer();

		CorrectTheQuestionAnswer(Quizz, QuestionNumber);
	}
	Quizz.IsPass = (Quizz.NumberOfCorrectAnswer >= Quizz.NumberOfWrongAnswer);
}

string GetFinalResultsText(bool Pass)
{
	if (Pass)
		return "PASS :-)";
	else
		return "FAIL :-(";
}

string GetQuestionLeverText(enQuestionLevel QuestionLevel)
{
	string arr[4] = { "Easy","Med","Hard","Mix" };
	return arr[QuestionLevel - 1];
}

void PrintQuizzResults(stQuizzInfo Quizz)
{
	cout << endl;
	cout << "---------------------------------\n\n";
	cout << "Final Results is " << GetFinalResultsText(Quizz.IsPass) << endl;
	cout << "----------------------------------\n\n";
	cout << "Number of Questions : " << Quizz.NumberofQuestion << endl;
	cout << "Question Level      : " << GetQuestionLeverText(Quizz.QuestionLevel) << endl;
	cout << "Operation Type      : " << GetOperationTypeSimbol(Quizz.OperationTybe) << endl;
	cout << "Number of rigth Answer : " << Quizz.NumberOfCorrectAnswer << endl;
	cout << "Number of wrong Answer : " << Quizz.NumberOfWrongAnswer << endl;
	cout << "-----------------------------------\n";
}


void PlayGame()
{
	stQuizzInfo Quizz;
	Quizz.NumberofQuestion = ReadHowManyQuestion();
	Quizz.QuestionLevel = ReadQuestionLevel();
	Quizz.OperationTybe = ReadOperationType();

	GenerateQuizz(Quizz);
	AskAndCorrectQuestionListAnswer(Quizz);
	PrintQuizzResults(Quizz);

	SetScreenColor(Quizz.IsPass);
}

void ResetScreen()
{
	system("cls");
	system("color 0F");
}

void StartGame()
{
	string Again ="Yes";
	do {
		ResetScreen();
		PlayGame();

		cout << endl << "Do you want to play again ? [Yes] or [No] : ";
		cin >> Again;
	} while (Again == "Yes" || Again == "yes");

}

int main()
{
	srand((unsigned)time(NULL));

	StartGame();
	
}
 