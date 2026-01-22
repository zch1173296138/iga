/**
* @file
* @brief   This class is used to set the background color. 
* The colors are divided into top color and bottom color.
* @version  v1.0.0
* @date     4/20/2024
* @author   xs
* @par Copyright(c): Hangzhou Dianzi University iGame Laboratory
* @par History:
*    v1.0.0: xs, 4/20/2024, first create this file\n
*/

#ifndef iGameBackground_h
#define iGameBackground_h

#include "iGameDataArrayTemplate.h"

IGAME_NAMESPACE_BEGIN
class iGameDataArray;
class iGameBackground :public iGameObject {
	iGameDefineNewObjectMacro(iGameBackground, iGameObject);
public:
	static iGameBackground* New() { return new iGameBackground; }
	~iGameBackground() {};

	/** 
    * @brief This enumeration defines the default background color
    * @A_B A is the top color while B is the bottom color
    */
	enum BackgroundType {
		GRAY_WHITE,
		BULE_WHITE,
		WARM_WHITE
	};
	/**
    * @brief Get the top color
    * return Top color
    */
	float* GetTopColor() {
		return topColor;
	}	
	/**
	* @brief Get the bottom color
	* return Bottom color
	*/
	float* GetBottomColor() {
		return bottomColor;
	}	
	/**
	* @brief Update the top color with RGB type
	* @param r red
	* @param g green
	* @param b blue
	*/
	const void UpdateTopColor(float r, float g, float b) {
		topColor[0] = r;
		topColor[1] = g;
		topColor[2] = b;
	}
	/**
	* @brief Update the top color with RGB type
	* @param r red
	* @param g green
	* @param b blue
	*/
	const void UpdateTopColor(double r, double g, double b) {
		topColor[0] = r;
		topColor[1] = g;
		topColor[2] = b;
	}
	/**
	* @brief Update the top color with RGB type
	* @param color[3] The color with RGB type
	*/
	const void UpdateTopColor(float color[3]) {
		UpdateTopColor(color[0], color[1], color[2]);
	}
	/**
	* @brief Update the bottom color with RGB type
	* @param r red
	* @param g green
	* @param b blue
	*/
	const void UpdateBottomColor(float r, float g, float b) {
		bottomColor[0] = r;
		bottomColor[1] = g;
		bottomColor[2] = b;
	}
	/**
	* @brief Update the bottom color with RGB type
	* @param r red
	* @param g green
	* @param b blue
	*/
	const void UpdateBottomColor(double r, double g, double b) {
		bottomColor[0] = r;
		bottomColor[1] = g;
		bottomColor[2] = b;
	}
	/**
	* @brief Update the bottom color with RGB type
	* @param color[3] The color with RGB type
	*/
	const void UpdateBottomColor(float color[3]) {
		UpdateBottomColor(color[0], color[1], color[2]);
	}
	/**
	* @brief Update the background color with RGB type
	* @param color[6] The first three digits represent the top color 
	* while the last three digits represent the bottom color 
	*/
	const void UpdateBackground(float color[6]) {
		UpdateTopColor(color[0], color[1], color[2]);
		UpdateBottomColor(color[3], color[4], color[5]);
	}
	/**
	* @brief Update the background color with default type
	* @param type The default background type you want to update
	*/
	const void UpdateBackground(BackgroundType type) {
		switch (type)
		{
		case iGame::iGameBackground::GRAY_WHITE:
			UpdateTopColor(0.2, 0.2, 0.2);
			UpdateBottomColor(0.8, 0.8, 0.8);
			break;
		case iGame::iGameBackground::BULE_WHITE:
			UpdateTopColor(0.2, 0.2, 0.8);
			UpdateBottomColor(0.8, 0.8, 0.8);
			break;
		case iGame::iGameBackground::WARM_WHITE:
			UpdateTopColor(0.8, 0.8, 0.2);
			UpdateBottomColor(0.8, 0.8, 0.8);
			break;
		default:
			UpdateTopColor(0.0, 0.0, 0.0);
			UpdateBottomColor(1.0, 1.0, 1.0);
			break;
		}
	}

protected:
	iGameBackground() {
		topColor[0] = 0.0;
		topColor[1] = 0.0;
		topColor[2] = 0.0;
		bottomColor[0] = 1.0;
		bottomColor[1] = 1.0;
		bottomColor[2] = 1.0;
	}
	float topColor[3]; // top color
	float bottomColor[3];// bottom color
};
IGAME_NAMESPACE_END
#endif