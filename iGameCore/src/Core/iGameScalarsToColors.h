/**
* @file
* @brief   This class is used to convert array data into color data. Array data is usually scalar and vector. 
* It supports calculation of single component and local magnitude or global magnitude of vector.
* The range size of the conversion can be set or based on the array data.
* The converted color is RGB color or RGBA color, "A" is the alpha, means the opacity, but not used yet.
* @version  v1.0.0
* @date     4/20/2024
* @author   xs
* @par Copyright(c): Hangzhou Dianzi University iGame Laboratory
* @par History:
*    v1.0.0: xs, 4/20/2024, first create this file\n
*/
#ifndef iGameScalarsToColors_h
#define iGameScalarsToColors_h
#include "iGameDataArray.h"
#include "iGameColorMap.h"

IGAME_NAMESPACE_BEGIN
class iGameDataArray;

class iGameScalarsToColors :public iGameColorMap {
	iGameDefineNewObjectMacro(iGameScalarsToColors, iGameColorMap);
public:
	static iGameScalarsToColors* New() { return new iGameScalarsToColors; }
	~iGameScalarsToColors();

	/**
	* @brief Get the range of scaled data
	* @return Returns a float array of length 2, the first data is the minimum value 
	* and the second data is the maximum value
	*/
	virtual float* GetRange();
	/**
	* @brief Initialize the range of scaled data with the array data
	* @param input Is the array data used to initialize range.
	* The data uses the magnitude of array.
	*/
	virtual void InitRange(iGameDataArray* input) {
		this->SetVectorModeToMagnitude();
		InitRange(input, 0, -1);
	}
	/**
	* @brief Initialize the range of scaled data with the array data
	* @param input Is the array data used to initialize range.
	* @param component The component of array date used to initialize range.
	*/
	virtual void InitRange(iGameDataArray* input, int component) {
		this->SetVectorModeToComponent();
		InitRange(input, component, 1);
	}
	/**
	* @brief Initialize the range of scaled data with the array data
	* @param input Is the array data used to initialize range.
	* @param component The start component of array date used to initialize range.
	* note the index of component is started from zero.
	* @param size The size of array date used to initialize range, start with the component you set.
	*/
	virtual void InitRange(iGameDataArray* input, int component, int size);
	/**
	* @brief Set the range of scaled data with the array data
	* @param min The minimum of the range.
	* @param max The maximum of the range.
	*/
	virtual void SetRange(float min, float max);
	/**
	* @brief Set the range of scaled data with the array data
	* @param rng[2] The minimum and maximum of the range.
	*/
	virtual void SetRange(const float rng[2]) { this->SetRange(rng[0], rng[1]); }
	/**
	* @brief Map the value to rgb. Note the value is not scaled, so you need give the shift and scale to scale the value
	* @return The unsignend char array, means the rgb data with range 0-255
	* @param shift The shift of the value.
	* @param scale The scale of the value.
	*/
	virtual const unsigned char* MapValue(float v, float& shift, float& scale);
	/**
	* @brief Map the value to rgb. Note the value is not scaled, so you need give the shift and scale to scale the value
	* @return return the float array, means the rgb data with range 0.0-1.0
	* @param shift The shift of the value.
	* @param scale The scale of the value.
	*/
	virtual const float* MapValueToRGB(float v, float& shift, float& scale);
	/**
	* @brief Compute the shift and scale. Note the length of range may be zero, this function will limit the scale range
	* The two params will changed after compute.
	*/
	inline void iGameScalarsToColorsComputeShiftScale(float& shift, float& scale);
    /**
	* @brief Get Color with the value, shift and scale.
	* @param v The value
	* @param rgb[3] The rgb data, will changed after compute.
	* @param shift The shift of the value.
	* @param scale The scale of the value.
	*/
	virtual void GetColor(float v, float rgb[3], float& shift, float& scale);
	/**
	* @brief Get Color with the value, shift and scale. Note the value is not scaled, 
	* so this function will compute the shift and scale firstly. 
	* @param v The value
	* @param rgb[3] The rgb data, will changed after compute.
	*/
	virtual void GetColor(float v, float rgb[3]) {
		float shift = 0.0, scale = 1.0;
		this->iGameScalarsToColorsComputeShiftScale(shift, scale);
		GetColor(v, rgb, shift, scale);
	}
	/**
	* @brief Get the opacity with the value, temporarily fixed return 1.0.
	*/
	virtual float GetOpacity(float v) { return 1.0; };
	/**
	* @brief Set the opacity.
	*/
	virtual void SetAlpha(float alpha);
	/**
	* @brief Get the luminance with no scaled value x, note the value is not scaled,
	so you need give the shift and scale to scale the value
	*/
	float GetLuminance(float x, float& shift, float& scale)
	{
		float rgb[3];
		this->GetColor(x, rgb, shift, scale);
		return static_cast<float>(rgb[0] * 0.30 + rgb[1] * 0.59 + rgb[2] * 0.11);
	}
	/**
	* @brief Map scalars, return the color array with float type.
	* @return Return the color array.
	* @param scalars The value array you want to compute colors
	* @param component the dimension that needs to be mapped,
	* note the index of component is started from zero.
	* if component<0, means using magnitude to compute.
	* @param outputFormat The color's dimension that return,
	* 3 means the rgb, 4 means the rgba, 1 means the Grayscale
	*/
	virtual iGameFloatArray* MapScalars(
		iGameDataArray* scalars, int component, int outputFormat = 3);
	/**
	* @brief Map scalars with magnitude type, return the color array with float type.
	*/
	virtual iGameFloatArray* MapScalars(iGameDataArray* scalars) {
		return MapScalars(scalars, -1, 3);
	}
	/**
	* @brief Map scalars, return the color array with unsigned char type.
	* @return Return the color array.
	* @param scalars The value array you want to compute colors
	* @param component the dimension that needs to be mapped,
	* note the index of component is started from zero.
	* if component<0, means using magnitude to compute.	
	* @param outputFormat The color's dimension that return,
	* 3 means the rgb, 4 means the rgba, 1 means the Grayscale
	*/
	//virtual iGameUnsignedCharArray* MapScalars(
	//	iGameAbstractArray* scalars, int component, int outputFormat = 3);
	
	
	/**
	* @brief Set map mode. Component means the single-dimensional,
	* magnitude means the mixed-dimensional, need compute the magnitude
	* RGBColors means the data is rgb color, didn't need to compute value
	*/
	void SetVectorModeToMagnitude();
	void SetVectorModeToComponent();
	void SetVectorModeToRGBColors();
	/**	
	* @brief Set map mode. There are three types in total. The first is calculated according to component, 
	* the second is calculated according to magnitude, and the third is to directly use array as color.
	*/
	enum VectorMode
	{
		MAGNITUDE = 0,
		COMPONENT = 1,
		RGBCOLORS = 2
	};
	void SetVectorMode(VectorMode m) { this->VectorMode = m; };


	/**	
	* @brief Map vector array to color array.
	* @param input The vector array.
	* @param output The color array.
	* @param outputFormat The color's dimension that you want.
	* @param vectorComponent The start dimension to map.
	* note the index of component is started from zero.
	* if component<0, means using magnitude to compute.	
	* @param vectorSize The size of dimension to map.
	* for example, vectorComponent=0，vectorSize=1
	* means the first dimension to compute color
	*/
	void MapVectorsThroughTable(iGameDataArray* input, iGameFloatArray* output, int outputFormat,
		int vectorComponent, int vectorSize);
	/**	
	* @brief Map vector array to color array with magnitude type.
	* @param input The vector array.
	* @param output The color array.
	* @param outputFormat The color's dimension that you want.
	*/
	void MapVectorsThroughTable(iGameDataArray* input, iGameFloatArray* output, int outputFormat) {
		this->MapVectorsThroughTable(input, output, outputFormat, -1, -1);
	}
	/**	
	* @brief Change real rgb (range 0.0 to 1.0) to unsigned char type (0-255).
	* @param t The real value.
	*/
	template <typename T>
	static unsigned char ColorToUChar(T t)
	{
		return static_cast<unsigned char>(t);
	}
	/**	
	* @brief Change real rgb (range 0.0 to 1.0) to unsigned char type (0-255).
	* @param t The real value.
	* @param dest The unsigned char value.
	*/
	template <typename T>
	static void ColorToUChar(T t, unsigned char* dest) {
		*dest = ColorToUChar(t);
	}

	/**	
	* @brief Get the VectorMode to map.
	*/
	int GetVectorMode() { return this->VectorMode; };
	/**	
	* @brief Get the VectorComponent to start.
	*/
	int GetVectorComponent() { return this->VectorComponent; };
	/**	
	* @brief Get the VectorSize to map.
	*/
	int GetVectorSize() { return this->VectorSize; };

protected:
	iGameScalarsToColors();

	unsigned char RGBABytes[4];
	float Alpha;

	VectorMode VectorMode;
	int VectorComponent;
	int VectorSize;

private:
	float RGB[3];
	float InputRange[2];
};

template <>
inline unsigned char iGameScalarsToColors::ColorToUChar(double t)
{
	double temp = (t * 255.0) + 0.5;
	return static_cast<unsigned char>(temp);
}
template <>
inline unsigned char iGameScalarsToColors::ColorToUChar(float t)
{
	float temp = (t * 255.0) + 0.5;
	return static_cast<unsigned char>(temp);
}

IGAME_NAMESPACE_END
#endif