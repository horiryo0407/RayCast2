#pragma once
#include "Engine\\GameObject.h"
#include <windows.h>


namespace
{
	const int XSIZE{ 15 };
	const int ZSIZE{ 15 };
	const int MODEL_NUM{ 5 };
}


enum BLOCK_TYPE
{
	DEFAULT, BRICK, GRASS, SAND, WATER
};


struct sData
{
	BLOCK_TYPE type;//ブロックのタイプ
	int height;//ブロックを積む高さ
};



class Stage :
	public GameObject
{
public:
	void SetBlock(BLOCK_TYPE type, int x, int z) { GetT(x, z).type = type; }
	void SetBlockHeight(int x, int z, int height) { GetT(x, z).height = height; }
	sData& GetT(int x, int z) { return sTable[z][x]; }
public:
	Stage(GameObject *parent);
	~Stage();
	void Initialize() override;
	void Update() override;
	void Draw()override;
	void Release()override;
	void SaveMap(const std::string& filename);
	void LoadMap(const std::string& filename);
	BOOL localProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
	//操作パネル用プロシージャ
	BOOL manuProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

	
private:
	sData sTable[ZSIZE][XSIZE];
	int hModel[MODEL_NUM];
	int mode_; //０：上げる　１：下げる　２：種類変更
	int select_; //ボックスの種類
	

};

