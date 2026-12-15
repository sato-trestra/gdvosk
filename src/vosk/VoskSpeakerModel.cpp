// Copyright (C) 2024 Jarl Gullberg
// SPDX-License-Identifier: MIT
// Modified 2026-12 by sato-trestra (Kotodama fork): UTF-8 strings and native model paths.


#include "VoskSpeakerModel.h"

#include <godot_cpp/classes/project_settings.hpp>

#include "../helpers/native_path.h"

using namespace gdvosk;
using namespace godot;

VoskSpeakerModel::~VoskSpeakerModel()
{
    if (_model != nullptr)
    {
        vosk_spk_model_free(_model);
    }
}

Error VoskSpeakerModel::load(const String& path)
{
    auto globalized_path = ProjectSettings::get_singleton()->globalize_path(path);
    if (globalized_path == "")
    {
        return ERR_FILE_BAD_PATH;
    }

    auto model = vosk_spk_model_new(to_native_path(globalized_path).c_str());
    if (model == nullptr)
    {
        return ERR_FILE_CORRUPT;
    }

    if (_model != nullptr)
    {
        vosk_spk_model_free(_model);
    }

    _model = model;
    return OK;
}

VoskSpkModel* VoskSpeakerModel::get_ptr() const
{
    return _model;
}

void VoskSpeakerModel::_bind_methods()
{
    ClassDB::bind_method(D_METHOD("load"), &VoskSpeakerModel::load);
}
