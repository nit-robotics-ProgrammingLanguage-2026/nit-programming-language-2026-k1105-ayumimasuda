#include <stdio.h>

int main(void)
{
    char fileName[100];
    FILE *filePointer;

    scanf("%99s", fileName);

    filePointer = fopen(fileName, "r");

    if (filePointer == NULL)
    {
        printf("NG\n");
        return 0;
    }

    int studentId;
    char studentName[100];
    int englishScore;
    int mathScore;

    int highestTotal = 0;
    char highestName[100];
    int hasData = 0;

    /* ファイルの全レコードを順に読み込む */
    while (fscanf(filePointer, "%d %99s %d %d",
                  &studentId,
                  studentName,
                  &englishScore,
                  &mathScore) == 4)
    {
        int totalScore = englishScore + mathScore;

        /* 初回または最高得点を更新した場合 */
        if (!hasData || totalScore > highestTotal)
        {
            highestTotal = totalScore;

            int nameIndex = 0;
            while (studentName[nameIndex] != '\0')
            {
                highestName[nameIndex] = studentName[nameIndex];
                nameIndex++;
            }
            highestName[nameIndex] = '\0';

            hasData = 1;
        }
    }

    if (!hasData)
    {
        printf("EMPTY\n");
    }
    else
    {
        printf("%s %d\n", highestName, highestTotal);
    }

    fclose(filePointer);

    return 0;
}
