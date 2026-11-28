#ifndef XBOX360_PLACE_RUNTIME_H
#define XBOX360_PLACE_RUNTIME_H

#include <string>

namespace Xbox360
{
    enum class PlaceOpenResult
    {
        ReadyForDeserializer,
        FileNotFound,
        InvalidPath,
        IoError
    };

    // Platform-side file probe is implemented. Serializer/DataModel integration
    // is deliberately represented as a separate, explicit next layer.
    PlaceOpenResult probePlaceFile(const std::string& contentPath);
}

#endif
