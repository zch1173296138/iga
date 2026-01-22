//
// Created by m_ky on 2024/5/8.
//

/**
 * @class   iGameAnimationDataSets
 * @brief   iGameAnimationDataSets's brief
 */
#pragma once

#include <iGameDataSet.h>


IGAME_NAMESPACE_BEGIN
class iGameAnimationData : public iGameObject {
	iGameDefineNewObjectMacro(iGameAnimationData, iGameObject);
public:
	static iGameAnimationData* New() { return new iGameAnimationData; }
	iGameAnimationData() = default;

	void SetDataSets(std::vector<iGameDataSet*>& _dataSets) {
		dataSets = _dataSets;
	}

	void SetTimeSteps(std::vector<float>& _time) {
		timeSteps = _time;
		timeStepNum = (int)_time.size();
	}

	void ProcessInterpolate(int keyframe_0, float t, int scalarIdx = -1) {
		int keyframe_1 = keyframe_0 + 1;
		delete interpolate_Points;
		interpolate_Points = iGamePoints::New();

		int pointNum = dataSets[0]->GetNumberOfPoints();
		interpolate_Points->Resize(pointNum);
		const auto& points_0 = dataSets[keyframe_0]->GetPoints();
		const auto& points_1 = dataSets[keyframe_1]->GetPoints();
		Point p_0, p_1, p_inter;
		for (int i = 0; i < pointNum; i++)
		{
			p_0 = points_0->GetPoint(i);
			p_1 = points_1->GetPoint(i);
			p_inter = p_0 + 1.0 * t * (p_1 - p_0);
			interpolate_Points->AddPoint(p_inter);
		}
		if (~scalarIdx)
		{
			delete interpolate_Scalar;
			interpolate_Scalar = iGameFloatArray::New();
			auto floatArray_0 = dynamic_cast<iGameFloatArray*>(dataSets[keyframe_0]->GetPointData()->GetScalars(scalarIdx));
			int num = floatArray_0->GetNumberOfValues();
			interpolate_Scalar->Resize(num);
			interpolate_Scalar->SetName(floatArray_0->GetName());
			interpolate_Scalar->SetNumberOfComponents(floatArray_0->GetNumberOfComponents());
			auto array_0 = floatArray_0->GetRawPointer();
			auto array_1 = dynamic_cast<iGameFloatArray*>(dataSets[keyframe_1]->GetPointData()->GetScalars(scalarIdx))->GetRawPointer();

			for (int i = 0; i < num; i++)
			{
				interpolate_Scalar->AddValue(array_0[i] + t * (array_1[i] - array_0[i]));
			}
		}
	}

	~iGameAnimationData() {
		for (auto& dataSet : dataSets) delete dataSet;
		delete interpolate_Points;
		delete interpolate_Scalar;
	}
public:
	std::vector<iGameDataSet*> dataSets;
	std::vector<float> timeSteps;

	iGameFloatArray* interpolate_Scalar{ nullptr };
	iGamePoints* interpolate_Points{ nullptr };
	int timeStepNum{ 0 };
};

IGAME_NAMESPACE_END