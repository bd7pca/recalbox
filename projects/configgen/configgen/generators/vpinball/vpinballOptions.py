#!/usr/bin/env python3

default_player = {
    "SoundDevice": "-1",
    "BGSet": "2",
    "BallTrail": "",
    "BallTrailStrength": "",
}

default_standalone = {
    "PinMAMEPath": "./",
    "B2SWindows": "0",
    "PinMAMEWindow": "1",
    "PinMAMEWindowX": "",
    "PinMAMEWindowY": "",
    "PinMAMEWindowWidth": "",
    "PinMAMEWindowHeight": "",
    "PinMAMEWindowRotation": "",
    "FlexDMDWindow": "",
    "FlexDMDWindowX": "",
    "FlexDMDWindowY": "",
    "FlexDMDWindowWidth": "",
    "FlexDMDWindowHeight": "",
    "FlexDMDWindowRotation": "",
}

default_fss = {
    "PinMAMEWindow": "1",
    "FlexDMDWindow": "1",
    "PinMAMEWindowRotation": "3",
    "FlexDMDWindowRotation": "3",
    "FlexDMDWindowWidth": "64",
    "FlexDMDWindowHeight": "256",
    "PinMAMEWindowWidth": "64",
    "PinMAMEWindowHeight": "256",
}

profile_perf = {
    "1": {
        "FXAA": "0",
        "Sharpen": "0",
        "DisableAO": "1",
        "DynamicAO": "0",
        "SSRefl": "0",
        "PFReflection": "3",
        "ForceAnisotropicFiltering": "0",
        "AlphaRampAccuracy": "5",
    },
    "2": {
        "FXAA": "",
        "Sharpen": "",
        "DisableAO": "",
        "DynamicAO": "",
        "SSRefl": "",
        "PFReflection": "",
        "ForceAnisotropicFiltering": "",
        "AlphaRampAccuracy": "",
    },
    "3": {
        "FXAA": "3",
        "Sharpen": "2",
        "DisableAO": "0",
        "DynamicAO": "1",
        "SSRefl": "1",
        "PFReflection": "5",
        "ForceAnisotropicFiltering": "1",
        "AlphaRampAccuracy": "10",
    },
}
