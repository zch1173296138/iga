//
// Created by m_ky on 2024/6/18.
//

#include "iGameVTMReader.h"
#include <iGameVTSReader.h>
#include <iGameVTUReader.h>
#include <iGameAnimationData.h>

/**
 * @class   iGameVTMReader
 * @brief   iGameVTMReader's brief
 */

/*
 *
 * <?xml version="1.0"?>
<VTKFile type="vtkMultiBlockDataSet" version="1.0" byte_order="LittleEndian" header_type="UInt64">
  <vtkMultiBlockDataSet>
    <Block index="0" name="Mesh">
      <DataSet index="0" file="ex4-2-1_0/ex4-2-1_0_0_0.vtu"/>
      <DataSet index="1" file="ex4-2-1_0/ex4-2-1_0_1_0.vtu"/>
      <DataSet index="2" file="ex4-2-1_0/ex4-2-1_0_2_0.vtu"/>
    </Block>
  </vtkMultiBlockDataSet>
  <FieldData>
    <DataArray type="Float64" Name="TimeValue" NumberOfTuples="1" format="ascii" RangeMin="0" RangeMax="0">
      0
    </DataArray>
  </FieldData>
</VTKFile>

 *
 * */

iGame::iGameVTMReader::iGameVTMReader() {
    iGameVtsReader = new iGameVTSReader;
    iGameVtuReader = new iGameVTUReader;
}

iGame::iGameVTMReader::~iGameVTMReader() {
    delete iGameVtsReader;
    delete iGameVtuReader;
}

void iGame::iGameVTMReader::setAnimationData(iGame::iGameAnimationData *aniData) {
    ani_data = aniData;
}

bool iGame::iGameVTMReader::ReadFileToMesh(const std::string &filePath) {

    return false;
}



