#include <iostream>
#include <string>
#include <cstdlib>  
#include <ctime> 

using namespace std;

enum enQuizLevel { Easy = 1, Med = 2, Hard = 3, mix = 4 };
enum enOperationType { Add = 1, Substruct = 2, Multiple = 3, Dividion = 4, Mix = 5 };

struct stQuizInfo
{
    short HowManyQuestion = 0;
    enQuizLevel QuestionLevel;
    enOperationType OperationType;
    short RightAnswer;
    short WrongAnswer;
};
struct stQuestion
{
    int Number1;
    int Number2;
    enOperationType Operation;
    enQuizLevel Level;
    int CorrectAnswer;
};
int RandomNumber(int From, int To)
{
    int randomNumber = rand() % (To - From + 1) + From;

    return randomNumber;

}
string OperationType(enOperationType OperationType)

{
    string arrOperationType[5] = { "Add","Substruct","Multiple","Dividion","Mix" };

    return arrOperationType[OperationType];

}
string StudentChoice(enQuizLevel QuizLevel)

{
    string arrStudentChoice[4] = { "Easy","Med","Hard","Mix" };

    return arrStudentChoice[QuizLevel - 1];

}
int GetRandomNumebr(enQuizLevel QuizLevel)
{
    switch (QuizLevel)

    {
    case enQuizLevel::Easy:
    {
        return RandomNumber(1, 10);
        break;
    }
    case enQuizLevel::Med:
    {
        return RandomNumber(10, 50);
        break;
    }
    case enQuizLevel::Hard:
    {
        return RandomNumber(50, 100);
        break;

    }

    case enQuizLevel::mix:
    {
        return RandomNumber(1, 100);
        break;
    }
    }
    return 0;
}
enOperationType GetRandomOperation()
{
    return (enOperationType)RandomNumber(1, 4);

}
stQuestion GenerateQuestion(enQuizLevel level, enOperationType OperationType)
{
    stQuestion QuestionResult;

    QuestionResult.Level = level;
    QuestionResult.Number1 = GetRandomNumebr(level);
    QuestionResult.Number2 = GetRandomNumebr(level);

    if (OperationType == enOperationType::Mix)
        QuestionResult.Operation = GetRandomOperation();
    else
        QuestionResult.Operation = OperationType;


    switch (QuestionResult.Operation)
    {

    case enOperationType::Add:
        QuestionResult.CorrectAnswer = QuestionResult.Number1 + QuestionResult.Number2;
        break;

    case enOperationType::Substruct:
        QuestionResult.CorrectAnswer = QuestionResult.Number1 - QuestionResult.Number2;
        break;

    case enOperationType::Multiple:
        QuestionResult.CorrectAnswer = QuestionResult.Number1 * QuestionResult.Number2;
        break;

    case enOperationType::Dividion:
        QuestionResult.CorrectAnswer = QuestionResult.Number1 / QuestionResult.Number2;
        break;
    }
    return QuestionResult;


}


enQuizLevel  ReadQuizLevel()
{
    int levelNumber;
    cout << "which level do you want to take ? [1]:Easy , [2]:Med, [3]: Hard, [4]:Mix: ";
    cin >> levelNumber;

    switch (levelNumber)
    {
    case 1:
    {
        return enQuizLevel::Easy;
        break;
    }
    case 2:
    {
        return enQuizLevel::Med;
        break;
    }
    case 3:
    {
        return enQuizLevel::Hard;
        break;
    }
    case 4:
    {
        return enQuizLevel::mix;
        break;
    }
    }

}
enOperationType ReadOperationType()
{
    int OperationType;
    cout << endl << "which Operation do you want to take ? [1]:Add , [2]:Substruct, [3]: Multiple, [4]:Dividion, [5]:Mix:? ";
    cin >> OperationType;

    switch (OperationType)
    {
    case 1:
    {
        return enOperationType::Add;
        break;
    }
    case 2:
    {
        return enOperationType::Substruct;
        break;
    }
    case 3:
    {
        return enOperationType::Multiple;
        break;
    }
    case 4:
    {
        return enOperationType::Dividion;
        break;
    }
    case 5:
        return enOperationType::Mix;

    }
}
short ReadHowManyaQuestion()
{
    short QuizQuestion;
    do
    {
        cout << "How Many question do want ? ";
        cin >> QuizQuestion;

    } while (QuizQuestion <= 0);

    return QuizQuestion;

}
char GetOperationSymbol(enOperationType Op)
{
    switch (Op)
    {
    case enOperationType::Add: return '+';
    case enOperationType::Substruct: return '-';
    case enOperationType::Multiple: return '*';
    case enOperationType::Dividion: return '/';
    default: return '?';
    }
}
bool CheckAnswer(stQuestion question)
{
    int userAnswer;

    cout << question.Number1 << " "
        << endl << question.Number2 << " " << GetOperationSymbol(question.Operation) << endl;

    cout << "____________" << endl;

    cin >> userAnswer;

    if (userAnswer == question.CorrectAnswer)
    {
        system("color 2F");
        cout << "Correct Answer!!\n" << endl;
        return true;
    }
    else
    {
        system("color 4F");
        cout << endl << "Wrong answer!\n";
        cout << "correct answer is :" << question.CorrectAnswer << endl;
        return false;
    }

}

void PrintResults(int correct, int wrong, int total) {
    cout << "\n\n=========== Results ===========\n\n";
    cout << "Total Questions: " << total << endl;
    cout << "Correct Answers: " << correct << endl;
    cout << "Wrong Answers: " << wrong << endl;
    cout << "Score: " << (correct * 100 / total) << "%" << endl;
    cout << "==============================\n\n";
}
void PlayMathGame()
{

    int NumberOfQuestions = ReadHowManyaQuestion();
    enQuizLevel QuizLevel = ReadQuizLevel();
    enOperationType OperationType = ReadOperationType();

    int CorrectCount = 0, WrongCount = 0;

    for (int i = 1; i <= NumberOfQuestions; i++)
    {
        cout << "Question [" << i << "/" << NumberOfQuestions << "]:" << endl;

        stQuestion Quiz = GenerateQuestion(QuizLevel, OperationType);
        bool IsCorrect = CheckAnswer(Quiz);

        if (IsCorrect)
            CorrectCount++;
        else
            WrongCount++;

    }
    PrintResults(CorrectCount, WrongCount, NumberOfQuestions);

}


int main()
{
    PlayMathGame();

    return 0;
}

