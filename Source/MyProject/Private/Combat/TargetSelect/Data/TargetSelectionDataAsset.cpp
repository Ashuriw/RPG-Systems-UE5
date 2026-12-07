// Fill out your copyright notice in the Description page of Project Settings.


#include "TargetSelectionDataAsset.h"
#include "TargetSelectionParams.h"

void UTargetSelectionDataAsset::ApplyToParams(FTargetSelectionParams& OutParams) const
{
    OutParams.SelectionMode = SelectionMode;
    OutParams.SearchRadius = SearchRadius;
    OutParams.MaxDistance = MaxDistance;
    OutParams.FOVDegrees = FOVDegrees;
    OutParams.bRequireLOS = bRequireLOS;
    OutParams.LOSGraceTime = LOSGraceTime;
    OutParams.TraceChannel = TraceChannel;
    OutParams.TargetActorClasses = TargetActorClasses;
    OutParams.bIgnoreDead = bIgnoreDead;
    OutParams.ScoreStrategy = ScoreStrategy;
    OutParams.DistanceWeight = DistanceWeight;
    OutParams.AngleWeight = AngleWeight;
    OutParams.ThreatWeight = ThreatWeight;
    OutParams.SwitchAngleThreshold = SwitchAngleThreshold;
    OutParams.bSwitchRespectFOV = bSwitchRespectFOV;
    OutParams.RequiredTargetTags = RequiredTargetTags;
    OutParams.BlockedTargetTags = BlockedTargetTags;
    OutParams.bRequireAllTags = bRequireAllTags;
    OutParams.MaxHistorySize = MaxHistorySize;
    OutParams.HistoryBonus = HistoryBonus;
    OutParams.HistoryDecayPerSecond = HistoryDecayPerSecond;
}