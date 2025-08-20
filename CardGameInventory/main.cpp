#include <iostream>
#include <vector>
#include <Windows.h>

#include "Card.h"

#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>

// 파일로부터 카드 정보 불러오는 함수
void FileRead(std::vector<Card*>& _vector, const char* _filePath)
{
	FILE* file = nullptr;
	fopen_s(&file, _filePath, "r");
	if (nullptr == file)
	{
		std::cerr << "파일을 읽지 못했습니다.\n";
		return;
	}

	// 확인할 파일 크기를 활용해 버퍼 할당
	char* buffer = new char[256];
	char* context = nullptr;
	memset(buffer, 0, 256);

	// 맨 위에 정보 나타낸 줄 제거용
	fgets(buffer, 256, file);

	// card 객체에 저장될 데이터 저장용
	int id = 0;
	char* name = nullptr;
	char* type = nullptr;
	int cost = 0;
	int rarity = 0;

	while (!feof(file))
	{
		int i = 0;

		// 한줄을 읽어와서 , 로 구분
		fgets(buffer, 256, file);
		char* data = strtok_s(buffer, ",", &context);
		while (data)
		{
			// 처음 읽은 정보 ID
			if (i == 0)
			{
				id = atoi(data);
			}
			// 두번째 읽은 정보 Name
			else if (i == 1)
			{
				name = data;
			}
			// 세번째 읽은 정보 Type
			else if (i == 2)
			{
				type = data;
			}
			// 네번째 읽은 정보 Cost
			else if (i == 3)
			{
				cost = atoi(data);
			}
			// 다섯번째 읽은 정보 Rarity
			else if (i == 4)
			{
				rarity = atoi(data);
			}

			// 이번 줄에서 읽은 횟수 추가
			++i;
			data = strtok_s(nullptr, ",", &context);
		}

		// 읽어들인 정보로 Card 객체 생성
		Card* card = new Card(id, name, type, cost, rarity);

		// 생성한 객체 vector 에 넣기
		_vector.emplace_back(card);
	}

	// 버퍼 해제
	delete[] buffer;

	// 파일 닫기
	fclose(file);
}

int main()
{
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

	// 카드 정보를 저장할 vector 변수
	std::vector<Card*> info;


	// 파일 읽어오기
	// 카드 정보를 저장한 txt 파일명 입력
	FileRead(info, "CardInfo.txt");

	// 현재 카드 인덱스
	int curIndex = 0;

	// 불러온 카드 정보의 개수
	int infoSize = info.size();

	// 좌, 우 키 기록용 변수
	// 현재 프레임 키 입력 상황
	bool isKeyDown[2] = { false, false };

	// 이전 프레임 키 입력 상황
	bool isKeyDownPrevious[2] = { false, false };

	// esc 종료 확인용
	bool isQuit = false;
	
	// 카드 변경 시 redraw 용
	bool isReDraw = false;

	while (!isQuit)
	{
		// 현재 프레임 키 입력 상황 받기
		isKeyDown[0] = GetAsyncKeyState(VK_LEFT) & 0x8000;
		isKeyDown[1] = GetAsyncKeyState(VK_RIGHT) & 0x8000;

		// 처음 false > 그림
		// 이후 키 입력으로 index에 변화가 생기면 그림
		if(!isReDraw)
		{
			system("cls");
			std::cout << "===========================================\n";
			std::cout << "Id: " << info[curIndex]->GetId() << "\n";
			std::cout << "Name: " << info[curIndex]->GetName() << "\n";
			std::cout << "Type: " << info[curIndex]->GetType() << "\n";
			std::cout << "Cost: " << info[curIndex]->GetCost() << "\n";
			std::cout << "Rarity: " << info[curIndex]->GetRarity() << "\n";
			std::cout << "===========================================\n";

			// 값 변경 전에 그리지 않도록 설정
			isReDraw = true;
		}

		// 키가 눌린 시점에만 카드가 넘어가도록 조건문 설정
		// 왼쪽 방향키 눌렸을 때
		if (isKeyDownPrevious[0] == false && isKeyDown[0] == true)
		{
			// index 감소
			--curIndex;

			// index가 0보다 작아지면
			if (curIndex < 0)
			{
				// 99로 이동해서 이동되도록 설정
				curIndex = infoSize - 1;
			}
			// 값이 변경되었으니 다시 그리도록 설정
			isReDraw = false;
		}

		// 오른쪽 방향키 눌렸을 때
		if (isKeyDownPrevious[1] == false && isKeyDown[1] == true)
		{
			// index 증가
			++curIndex;

			// index가 카드 수보다 많아지면
			if (curIndex >= infoSize)
			{
				// 처음으로 이동해서 이동되도록 설정
				curIndex = 0;
			}

			// 값이 변경되었으니 다시 그리도록 설정
			isReDraw = false;
		}

		// esc 키 입력 시 종료
		if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
		{
			isQuit = true;
		}

		// 현재 키 상태를 이전 프레임 키 상태에 저장
		for (int i = 0; i < 2; ++i)
		{
			isKeyDownPrevious[i] = isKeyDown[i];
		}
	}

	// 소멸자
	for (Card* cardObj : info)
	{
		if (nullptr != cardObj)
		{
			delete cardObj;
			cardObj = nullptr;
		}
	}
}