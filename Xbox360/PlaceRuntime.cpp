#include "PlaceRuntime.h"

#include <cstdio>

namespace Xbox360
{
    PlaceOpenResult probePlaceFile(const std::string& contentPath)
    {
        const std::string prefix("game:/Games/");
        if (contentPath.compare(0, prefix.size(), prefix) != 0)
            return PlaceOpenResult::InvalidPath;

        const std::string filename = contentPath.substr(prefix.size());
        if (filename.empty() || filename.find('/') != std::string::npos ||
            filename.find('\\\\') != std::string::npos ||
            filename.find("..") != std::string::npos)
            return PlaceOpenResult::InvalidPath;

        FILE* file = std::fopen(contentPath.c_str(), "rb");
        if (!file)
            return PlaceOpenResult::FileNotFound;

        const int closeResult = std::fclose(file);
        return closeResult == 0 ? PlaceOpenResult::ReadyForDeserializer : PlaceOpenResult::IoError;
    }
}
