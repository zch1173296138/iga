#ifndef iGameLocator_h
#define iGameLocator_h


#include "iGameDataSet.h"
IGAME_NAMESPACE_BEGIN
class iGameLocator : public iGameObject {
	iGameDefineNewObjectMacro(iGameLocator, iGameObject)
public:

	/**
	 * Initialize locator. Frees memory and resets object as appropriate.
	 */
	virtual void Initialize() 
	{
		this->FreeSearchStructure();
	}

	/**
	 * Build the locator from the input dataset. This will NOT do anything if
	 * UseExistingSearchStructure is on.
	 */
	virtual void BuildLocator() = 0;

	/**
	 * Free the memory required for the spatial data structure.
	 */
	virtual void FreeSearchStructure() = 0;

protected:
	iGameLocator() {}
	~iGameLocator() {}

	virtual void BuildLocatorInternal() {};

	iGameDataSet* DataSet;
	int Level;
	int MaxLevel;
};

IGAME_NAMESPACE_END
#endif