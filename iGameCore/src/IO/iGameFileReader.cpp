#include "iGameFileReader.h"
IGAME_NAMESPACE_BEGIN

iGameFileReader::iGameFileReader() {
	this->buffer = iGameCharArray::New();
	this->file_size = 0;
	const char* fname = nullptr;
	const char* IS = nullptr;
	this->SetProgressObserver(iGame::iGameManager::Instance()->GetProgressObserver());
}
iGameFileReader::~iGameFileReader() {
	delete this->buffer;
}

FILE* iGameFileReader::Open(const std::string& file_name)
{
	if (file_name.empty()) {
		return nullptr;
	}
	this->fname = file_name.data();
	return fopen(file_name.c_str(), "rb");
}

size_t iGameFileReader::GetFileSize() {
	return this->file_size;
}

bool iGameFileReader::ReadToBuffer(FILE* file_) {

	if (file_ == nullptr) return false;
	if (fseek(file_, SEEK_SET, SEEK_END) != 0) {
		return false;
	}
	this->file_size = static_cast<size_t>(_ftelli64(file_));
	rewind(file_);
	if (this->file_size == 0) {
		return false;
	}
	buffer->SetNumberOfValues(this->file_size);
	return fread(buffer->GetRawPointer(), 1, file_size, file_) == file_size;
}
bool iGameFileReader::ReadFileToBuffer(const std::string& file_name)
{
	FILE* file = Open(file_name);
	return ReadToBuffer(file);
}
bool iGameFileReader::WriteBufferToFile(const std::string& file_name)
{
	FILE* file = fopen(file_name.c_str(), "w");
	if (fwrite(buffer->GetRawPointer(), 1, file_size, file) == file_size) {
		fclose(file);
		return true;
	}
	fclose(file);
	return false;

}

bool iGameFileReader::ReadFileToMesh(const std::string& file_name)
{
	if (this->ReadFileToBuffer(file_name)) {
		this->ProcessBegin();
		this->IS = this->buffer->GetRawPointer();
		ParseBufferWithFileType();
		this->ProcessEnd();
		return true;
	}
	else {
		return false;
	}
}
bool iGameFileReader::WriteMeshToFile(const std::string& file_name)
{
	GenerateBufferWithFileType();
	file_size = buffer->GetNumberOfValues();
	if (!file_size)return false;
	return 	WriteBufferToFile(file_name);

}


//------------------------------------------------------------------------------
// Internal function to read in a line up to 256 characters.
// Returns zero if there was an error.
int iGameFileReader::ReadLine(char result[256])
{
	const char* lineEnd = strchr(this->IS, '\n');
	if (!lineEnd)lineEnd = this->buffer->GetRawPointer() + this->buffer->GetNumberOfValues() - 1;
	if (!this->IS || this->IS > lineEnd) {
		result[0] = '\0';
		return 0;
	}
	size_t slen = lineEnd - this->IS;
	std::memcpy(result, this->IS, slen);
	result[slen] = '\0';
	// remove '\r', if present.
	if (slen > 0 && result[slen - 1] == '\r') {
		result[slen - 1] = '\0';
	}
	this->IS = lineEnd + 1;
	return 1;
}

//------------------------------------------------------------------------------
// Internal function to read in a string up to 256 characters.
// Returns zero if there was an error.
int iGameFileReader::ReadString(char result[256])
{
	// Force the parameter to be seen as a 256-byte array rather than a decayed
	// pointer.
	while (*this->IS == ' ' || *this->IS == '\r' || *this->IS == '\n')this->IS++;
	const char* op = strchr(this->IS, ' ');
	const char* lineEnd = strchr(this->IS, '\n');
	if (!op || op > lineEnd) {
		op = lineEnd;
	}
	if (!op)op = this->buffer->GetRawPointer() + this->buffer->GetNumberOfValues() - 1;
	if (!this->IS || this->IS > op) {
		result[0] = '\0';
		return 0;
	}
	size_t slen = op - this->IS;
	std::memcpy(result, this->IS, slen);
	result[slen] = '\0';
	if (slen > 0 && result[slen - 1] == '\r') {
		result[slen - 1] = '\0';
	}
	this->IS = op;
	return 1;
}
int iGameFileReader::ReadString(std::string& result)
{
	while (*this->IS == ' ' || *this->IS == '\r' || *this->IS == '\n')this->IS++;
	const char* op = strchr(this->IS, ' ');
	const char* lineEnd = strchr(this->IS, '\n');
	if (!op || op > lineEnd) {
		op = lineEnd;
	}
	if (!op)op = this->buffer->GetRawPointer() + this->buffer->GetNumberOfValues() - 1;
	if (!this->IS || this->IS > op) {
		result = "";
		return 0;
	}
	result = std::string(this->IS, op);
	size_t slen = op - this->IS;
	if (slen > 0 && result[slen - 1] == '\r') {
		result = std::string(this->IS, op - 1);
	}
	this->IS = op + 1;
	return 1;
}

//------------------------------------------------------------------------------
// Internal function to read in an integer value.
// Returns zero if there was an error.
int iGameFileReader::Read(char* result)
{
	//int intData;
	//*this->IS >> intData;
	//if (this->IS->fail())
	//{
	//	return 0;
	//}
	//*result = (char)intData;
	return 1;
}
//------------------------------------------------------------------------------
int iGameFileReader::Read(char* data, size_t n)
{
	memcpy(data, this->IS, n);
	this->IS += n;
	return 1;
}
//------------------------------------------------------------------------------
int iGameFileReader::Read(unsigned char* result)
{
	//int intData;
	//*this->IS >> intData;
	//if (this->IS->fail())
	//{
	//	return 0;
	//}
	//*result = (unsigned char)intData;
	return 1;
}

//------------------------------------------------------------------------------
int iGameFileReader::Read(short* result)
{
	int intData;
	this->IS = mAtoi(this->IS, intData);
	*result = (short)intData;
	return 1;
}

//------------------------------------------------------------------------------
int iGameFileReader::Read(unsigned short* result)
{
	int intData;
	this->IS = mAtoi(this->IS, intData);
	*result = (unsigned short)intData;
	return 1;
}

//------------------------------------------------------------------------------
int iGameFileReader::Read(int* result)
{
	this->IS = mAtoi(this->IS, *result);
	return 1;
}

//------------------------------------------------------------------------------
int iGameFileReader::Read(unsigned int* result)
{
	int intData;
	this->IS = mAtoi(this->IS, intData);
	*result = (unsigned int)intData;
	return 1;
}

//------------------------------------------------------------------------------
int iGameFileReader::Read(long* result)
{
	int intData;
	this->IS = mAtoi(this->IS, intData);
	*result = (long)intData;
	return 1;
}

//------------------------------------------------------------------------------
int iGameFileReader::Read(unsigned long* result)
{
	int intData;
	this->IS = mAtoi(this->IS, intData);
	*result = (unsigned long)intData;
	return 1;
}

//------------------------------------------------------------------------------
int iGameFileReader::Read(long long* result)
{
	int intData;
	this->IS = mAtoi(this->IS, intData);
	*result = (long long)intData;
	return 1;
}

//------------------------------------------------------------------------------
int iGameFileReader::Read(unsigned long long* result)
{
	int intData;
	this->IS = mAtoi(this->IS, intData);
	*result = (unsigned long long)intData;
	return 1;
}

//------------------------------------------------------------------------------
int iGameFileReader::Read(float* result)
{
	this->IS = mAtof(this->IS, *result);
	return 1;
}

//------------------------------------------------------------------------------
int iGameFileReader::Read(double* result)
{
	this->IS = mAtof(this->IS, *result);
	return 1;
}


char* iGameFileReader::LowerCase(char* str, const size_t len)
{
	size_t i;
	char* s;

	for (i = 0, s = str; *s != '\0' && i < len; s++, i++)
	{
		*s = tolower(*s);
	}
	return str;
}
//------------------------------------------------------------------------------
int iGameFileReader::DecodeString(char* resname, const char* name)
{
	if (!resname || !name)
	{
		return 0;
	}
	std::ostringstream str;
	size_t cc = 0;
	unsigned int ch;
	size_t len = strlen(name);
	size_t reslen = 0;
	char buffer[10] = "0x";
	while (name[cc])
	{
		if (name[cc] == '%')
		{
			if (cc <= (len - 3))
			{
				buffer[2] = name[cc + 1];
				buffer[3] = name[cc + 2];
				buffer[4] = 0;
				sscanf(buffer, "%x", &ch);
				str << static_cast<char>(ch);
				cc += 2;
				reslen++;
			}
		}
		else
		{
			str << name[cc];
			reslen++;
		}
		cc++;
	}
	strncpy(resname, str.str().c_str(), reslen + 1);
	resname[reslen] = 0;
	return static_cast<int>(reslen);
}
// General templated function to read data of various types.
template <class T>
int iGameReadBinaryData(iGame::iGameFileReader* self, T* data, int numTuples, int numComp)
{
	if (numTuples == 0 || numComp == 0)
	{
		// nothing to read here.
		return 1;
	}
	char line[256];

	// suck up newline
	//IS->getline(line, 256);
	//IS->read((char*)data, sizeof(T) * numComp * numTuples);
	self->ReadLine(line);
	if (!self->Read((char*)data, sizeof(T) * numComp * numTuples))
	{
		igDebug("Error reading binary data!");
		return 0;
	}
	data = (T*)data;
	return 1;
}

// General templated function to read data of various types.
template <class T>
int iGameReadASCIIData(iGame::iGameFileReader* self, T* data, int numTuples, int numComp)
{
	int i, j;

	for (i = 0; i < numTuples; i++) {
		for (j = 0; j < numComp; j++) {
			if (!self->Read(data)) {
				igDebug("Error reading ascii data. Possible mismatch of "
					"datasize with declaration.");
				return 0;
			}
			data++;
		}
	}
	return 1;
}

iGameDataArray* iGameFileReader::ReadArray(
	const char* dataType, int numTuples, int numComp)
{
	char* type = strdup(dataType);
	type = this->LowerCase(type);

	iGameDataArray* array;
	if (!strncmp(type, "bit", 3))
	{
		/*	array = vtkBitArray::New();
			array->SetNumberOfComponents(numComp);
			if (numTuples != 0 && numComp != 0)
			{
				unsigned char* ptr = ((vtkBitArray*)array)->WritePointer(0, numTuples * numComp);
				if (this->FileType == IGAME_BINARY)
				{
					char line[256];
					this->IS->getline(line, 256);
					this->IS->read((char*)ptr, sizeof(unsigned char) * (numTuples * numComp + 7) / 8);
					if (this->IS->eof())
					{
						igError( "Error reading binary bit array!");
						free(type);
						array->Delete();
						return nullptr;
					}
				}
				else
				{
					int b;
					for (int i = 0; i < numTuples; i++)
					{
						for (int j = 0; j < numComp; j++)
						{
							if (!this->Read(&b))
							{
								vtkErrorMacro("Error reading ascii bit array! tuple: " << i << ", component: " << j);
								free(type);
								array->Delete();
								return nullptr;
							}
							else
							{
								((vtkBitArray*)array)->SetValue(i * numComp + j, b);
							}
						}
					}
				}
			}*/
	}

	else if (!strcmp(type, "char") || !strcmp(type, "signed_char"))
	{
		array = iGameCharArray::New();
		array->SetNumberOfComponents(numComp);
		array->SetNumberOfTuples(numTuples);
		char* ptr = ((iGameCharArray*)array)->GetRawPointer();
		if (this->FileType == IGAME_BINARY)
		{
			iGameReadBinaryData(this, ptr, numTuples, numComp);
		}
		else
		{
			iGameReadASCIIData(this, ptr, numTuples, numComp);
		}
	}

	else if (!strncmp(type, "unsigned_char", 13))
	{
		array = iGameUnsignedCharArray::New();
		array->SetNumberOfComponents(numComp);
		array->SetNumberOfTuples(numTuples);
		unsigned char* ptr = ((iGameUnsignedCharArray*)array)->GetRawPointer();
		if (this->FileType == IGAME_BINARY)
		{
			iGameReadBinaryData(this, ptr, numTuples, numComp);
		}
		else
		{
			iGameReadASCIIData(this, ptr, numTuples, numComp);
		}
	}

	else if (!strncmp(type, "short", 5))
	{
		array = iGameShortArray::New();
		array->SetNumberOfComponents(numComp);
		array->SetNumberOfTuples(numTuples);
		short* ptr = ((iGameShortArray*)array)->GetRawPointer();
		if (this->FileType == IGAME_BINARY) {
			iGameReadBinaryData(this, ptr, numTuples, numComp);
			iGameByteSwap::Swap2BERange(ptr, numTuples * numComp);
		}
		else {
			iGameReadASCIIData(this, ptr, numTuples, numComp);
		}
	}

	else if (!strncmp(type, "unsigned_short", 14))
	{
		array = iGameUnsignedShortArray::New();
		array->SetNumberOfComponents(numComp);
		array->SetNumberOfTuples(numTuples);
		unsigned short* ptr = ((iGameUnsignedShortArray*)array)->GetRawPointer();
		if (this->FileType == IGAME_BINARY) {
			iGameReadBinaryData(this, ptr, numTuples, numComp);
			iGameByteSwap::Swap2BERange((short*)ptr, numTuples * numComp);
		}
		else {
			iGameReadASCIIData(this, ptr, numTuples, numComp);
		}
	}
	else if (!strncmp(type, "vtkidtype", 9)) {
		// currently writing vtkidtype as int.
		// may be long long,need to transfer
		array = iGameIntArray::New();
		array->SetNumberOfComponents(numComp);
		std::vector<int> buffer(numTuples * numComp);
		if (this->FileType == IGAME_BINARY) {
			iGameReadBinaryData(this, buffer.data(), numTuples, numComp);
			iGameByteSwap::Swap4BERange(buffer.data(), numTuples * numComp);
		}
		else {
			iGameReadASCIIData(this, buffer.data(), numTuples, numComp);
		}
		array->SetNumberOfTuples(numTuples);
		int* ptr2 = ((iGameIntArray*)array)->GetRawPointer();
		for (int idx = 0; idx < numTuples * numComp; idx++) {
			ptr2[idx] = buffer[idx];
		}
	}
	else if (!strncmp(type, "int", 3)) {
		array = iGameIntArray::New();
		array->SetNumberOfComponents(numComp);
		array->SetNumberOfTuples(numTuples);
		int* ptr = ((iGameIntArray*)array)->GetRawPointer();
		if (this->FileType == IGAME_BINARY) {
			iGameReadBinaryData(this, ptr, numTuples, numComp);
			iGameByteSwap::Swap4BERange(ptr, numTuples * numComp);
		}
		else {
			iGameReadASCIIData(this, ptr, numTuples, numComp);
		}
	}
	else if (!strncmp(type, "unsigned_int", 12)) {
		array = iGameUnsignedIntArray::New();
		array->SetNumberOfComponents(numComp);
		array->SetNumberOfTuples(numTuples);
		unsigned int* ptr = ((iGameUnsignedIntArray*)array)->GetRawPointer();
		if (this->FileType == IGAME_BINARY) {
			iGameReadBinaryData(this, ptr, numTuples, numComp);
			iGameByteSwap::Swap4BERange((int*)ptr, numTuples * numComp);
		}
		else
		{
			iGameReadASCIIData(this, ptr, numTuples, numComp);
		}
	}

	else if (!strncmp(type, "vtktypeint64", 12)) {
		array = iGameLongLongArray::New();
		array->SetNumberOfComponents(numComp);
		array->SetNumberOfTuples(numTuples);
		long long* ptr = ((iGameLongLongArray*)array)->GetRawPointer();
		if (this->FileType == IGAME_BINARY) {
			iGameReadBinaryData(this, ptr, numTuples, numComp);
			iGameByteSwap::Swap8BERange(ptr, numTuples * numComp);
		}
		else {
			iGameReadASCIIData(this, ptr, numTuples, numComp);
		}
	}
	else if (!strncmp(type, "vtktypeuint64", 13)) {
		array = iGameUnsignedLongLongArray::New();
		array->SetNumberOfComponents(numComp);
		array->SetNumberOfTuples(numTuples);
		unsigned long long* ptr = ((iGameUnsignedLongLongArray*)array)->GetRawPointer();
		if (this->FileType == IGAME_BINARY) {
			iGameReadBinaryData(this, ptr, numTuples, numComp);
			iGameByteSwap::Swap8BERange(ptr, numTuples * numComp);
		}
		else {
			iGameReadASCIIData(this, ptr, numTuples, numComp);
		}
	}

	else if (!strncmp(type, "float", 5)) {
		array = iGameFloatArray::New();
		array->SetNumberOfComponents(numComp);
		array->SetNumberOfTuples(numTuples);
		float* ptr = ((iGameFloatArray*)array)->GetRawPointer();
		if (this->FileType == IGAME_BINARY) {
			iGameReadBinaryData(this, ptr, numTuples, numComp);
			iGameByteSwap::Swap4BERange(ptr, numTuples * numComp);
		}
		else {
			iGameReadASCIIData(this, ptr, numTuples, numComp);
		}
	}

	else if (!strncmp(type, "double", 6)) {
		array = iGameDoubleArray::New();
		array->SetNumberOfComponents(numComp);
		array->SetNumberOfTuples(numTuples);
		double* ptr = ((iGameDoubleArray*)array)->GetRawPointer();
		if (this->FileType == IGAME_BINARY) {
			iGameReadBinaryData(this, ptr, numTuples, numComp);
			iGameByteSwap::Swap8BERange(ptr, numTuples * numComp);
		}
		else {
			iGameReadASCIIData(this, ptr, numTuples, numComp);
		}
	}
	else if (!strncmp(type, "variant", 7))
	{
		/*	array = iGameVariantArray::New();
			array->SetNumberOfComponents(numComp);
			for (int i = 0; i < numTuples; i++)
			{
				for (int j = 0; j < numComp; j++)
				{
					int t;
					std::string str;
					this->Read(&t);
					this->ReadString(str);
					std::vector<char> decoded(str.length() + 1);
					int decodedLength = this->DecodeString(decoded.data(), str.c_str());
					std::string decodedStr(decoded.data(), decodedLength);
					iGameVariant sv(decodedStr);
					iGameVariant v;
					switch (t)
					{
					case IG_CHAR:
						v = sv.ToChar();
						break;
					case IG_UNSIGNED_CHAR:
						v = sv.ToUnsignedChar();
						break;
					case IG_SHORT:
						v = sv.ToShort();
						break;
					case IG_UNSIGNED_SHORT:
						v = sv.ToUnsignedShort();
						break;
					case IG_INT:
						v = sv.ToInt();
						break;
					case IG_UNSIGNED_INT:
						v = sv.ToUnsignedInt();
						break;
					case IG_FLOAT:
						v = sv.ToFloat();
						break;
					case IG_DOUBLE:
						v = sv.ToDouble();
						break;
					case IG_LONG_LONG:
						v = sv.ToLongLong();
						break;
					case IG_UNSIGNED_LONG_LONG:
						v = sv.ToUnsignedLongLong();
						break;
					default:
						igError("Unknown variant type " << t);
					}
					((iGameVariantArray*)array)->InsertNextValue(v);
				}
			}*/
	}
	else {
		igError("Unsupported data type: " << type);
		free(type);
		return nullptr;
	}
	free(type);
	this->UpdateReadProgress();
	return array;
}

IGAME_NAMESPACE_END
