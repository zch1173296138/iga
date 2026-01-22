#ifndef iGameVolumeMeshBase_h
#define iGameVolumeMeshBase_h

#include "iGameMesh.h"
#include "iGameEdgeTable.h"
#include "iGameFaceTable.h"
#include "iGameStaticLinkArray.h"
#include "iGameLinkArray.h"
#include "iGameIdsArray.h"
#include "iGameLinkTable.h"

IGAME_NAMESPACE_BEGIN
class iGameVolumeMeshBase : public iGameMesh {
    iGameDefineNewObjectMacro(iGameVolumeMeshBase, iGameMesh);

public:
    ~iGameVolumeMeshBase();

    enum Neighbor {
        VERT2EDGE = 0,
        VERT2FACE,
        VERT2VOLUME,
        EDGE2FACE,
        EDGE2VOLUME,
        FACE2FACE,
        FACE2VOLUME,
        VOLUME2VOLUME,
        NUM_NEIGHBOR
    };

    virtual int GetEdgeVertIds(igIndex edgeId, igIndex* ids) = 0;
    virtual int GetFaceVertIds(igIndex faceId, igIndex* ids) = 0;
    virtual int GetFaceEdgeIds(igIndex faceId, igIndex* ids) = 0;

    virtual int GetVolumeVertIds(igIndex volumeId, igIndex* ids) = 0;
    virtual int GetVolumeEdgeIds(igIndex volumeId, igIndex* ids) = 0;
    virtual int GetVolumeFaceIds(igIndex volumeId, igIndex* ids) = 0;

    virtual size_t GetNumberOfEdges() const = 0;
    virtual size_t GetNumberOfFaces() const = 0;
    virtual size_t GetNumberOfVolumes() const = 0;

    /*======================构建邻接关系===========================*/
    // 构建所有且唯一的面
    virtual void BuildFaces() = 0;
    // 构建所有且唯一的边
    virtual void BuildEdges() = 0;

    // 构建顶点的邻接边
    virtual void BuildVertToEdgeLink() = 0;
    // 构建顶点的邻接面
    virtual void BuildVertToFaceLink() = 0;
    // 构建顶点的邻接体
    virtual void BuildVertToVolumeLink() = 0;

    // 构建边的邻接面
    virtual void BuildEdgeToFaceLink() = 0;
    // 构建边的邻接体
    virtual void BuildEdgeToVolumeLink() = 0;

    // 构建面的邻接面(公共边)
    // virtual void BuildFaceToFaceLink() = 0;
    // 构建面的邻接体
    virtual void BuildFaceToVolumeLink() = 0;

    // 构建体的邻接体(Shared Face)
    virtual void BuildVolumeToVolumeLink() = 0;

    /*======================获取邻接关系===========================*/
    // 获取顶点的邻接顶点(Shared Vertex)
    Links GetVertNeighborVerts(igIndex vertId);
    // 获取顶点的邻接边(Shared Vertex)
    Links GetVertNeighborEdges(igIndex vertId);
    // 获取顶点的邻接面(Shared Vertex)
    Links GetVertNeighborFaces(igIndex vertId);
    // 获取顶点的邻接体(Shared Vertex)
    Links GetVertNeighborVolumes(igIndex vertId);

    // 获取边的邻接面(Shared Edge)
    Links GetEdgeNeighborFaces(igIndex edgeId);
    // 获取边的邻接体(Shared Edge)
    Links GetEdgeNeighborVolumes(igIndex edgeId);
    // 获取边的 1-邻域面(Shared Vertex)
    Links GetEdgeRingFaces(igIndex edgeId);

    // 获取面的邻接面(Shared Edge)
    Links GetFaceNeighborFaces(igIndex faceId);
    // 获取面的邻接体(Shared Face)
    Links GetFaceNeighborVolumes(igIndex faceId);
    // 获取面的 1-邻域面(Shared Vertex)
    Links GetFaceRingFaces(igIndex faceId);

    // 获取体的邻接体(Shared Face)
    Links GetVolumeNeighborVolumes(igIndex volumeId);
    // 获取体的邻接体(Shared Edge)
    Links GetVolumeRingVolumes(igIndex volumeId);

    /*======================元素是否在边界===========================*/
    bool IsOnBoundaryVert(igIndex vertId);
    bool IsOnBoundaryEdge(igIndex edgeId);
    bool IsOnBoundaryFace(igIndex faceId);
    bool IsOnBoundaryVolume(igIndex volumeId);

    /*======================元素是否有效===========================*/
    bool IsValidVert(igIndex vertId);
    bool IsValidEdge(igIndex edgeId);
    bool IsValidFace(igIndex faceId);
    bool IsValidVolume(igIndex volumeId);

    /*======================获取元素序号===========================*/
    igIndex GetEdgeId(igIndex vertId1, igIndex vertId2);
    igIndex GetFaceId(igIndex* face, int size);

    /*=========================删除元素=============================*/
    // 调用后才能进行删除操作
    void RequestCellStatus();
    void DeleteVolume(igIndex volumeId, bool delete_isolated_vertices = true);
    void DeleteFace(igIndex faceId, bool delete_isolated_vertices = true);
    void DeleteEdge(igIndex edgeId, bool delete_isolated_vertices = true);
    void DeleteVertex(igIndex vertId, bool delete_isolated_vertices = true);

    enum BuildStatus {
        B_EDGE = 0,
        B_FACE,
        B_VERT2EDGE,
        B_VERT2FACE,
        B_VERT2VOLUME,
        B_EDGE2FACE,
        B_EDGE2VOLUME,
        B_FACE2FACE,
        B_FACE2VOLUME,
        B_VOLUME2VOLUME,
        NUM_BUILD_STATUS
    };

    bool NotBuildFace() const { return !this->BuildStatus[B_FACE]; }
    bool NotBuildEdge() const { return !this->BuildStatus[B_EDGE]; }
    bool NotBuildVert2Edge() const { return !this->BuildStatus[B_VERT2EDGE]; }
    bool NotBuildVert2Face() const { return !this->BuildStatus[B_VERT2FACE]; }
    bool NotBuildVert2Volume() const { return !this->BuildStatus[B_VERT2VOLUME]; }
    bool NotBuildEdge2Face() const { return !this->BuildStatus[B_EDGE2FACE]; }
    bool NotBuildEdge2Volume() const { return !this->BuildStatus[B_EDGE2VOLUME]; }
    bool NotBuildFace2Volume() const { return !this->BuildStatus[B_FACE2VOLUME]; }

    int GetReferenceCountOfVertex(igIndex vertId) const { return this->ReferenceCountOfVertex[vertId]; }
    int GetReferenceCountOfEdge(igIndex edgeId) const { return this->ReferenceCountOfEdge[edgeId]; }
    int GetReferenceCountOfFace(igIndex edgeId) const { return this->ReferenceCountOfFace[edgeId]; }

protected:
    iGameVolumeMeshBase() {};

    bool NotBuild(BuildStatus type) { return !this->BuildStatus[type]; }
    void MakeBuild(BuildStatus type) { this->BuildStatus[type] = true; }

    void DeleteVertReference(igIndex vertId, bool delete_isolated_vertices = true);
    void DeleteEdgeReference(igIndex edgeId, bool delete_isolated_vertices = true);
    void DeleteFaceReference(igIndex faceId, bool delete_isolated_vertices = true);

    iGameLinkTable* Tables[NUM_NEIGHBOR]{ nullptr };
    //iGameIdsArray* F2VTable{ nullptr };

    bool BuildStatus[NUM_BUILD_STATUS]{ false };

    std::vector<uint8_t> ReferenceCountOfVertex; // reference count with vertex to edge 
    std::vector<uint8_t> ReferenceCountOfEdge;   // reference count with edge to face 
    std::vector<uint8_t> ReferenceCountOfFace;   // reference count with face to volume 

    DeletedMap DelMask;
    bool Status{ false };
};
IGAME_NAMESPACE_END
#endif