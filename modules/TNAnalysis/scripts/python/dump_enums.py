#! /usr/bin/env python

import ROOT
ROOT.gROOT.SetBatch(True)
ROOT.PyConfig.DisableRootLogon = True
ROOT.PyConfig.IgnoreCommandLineOptions = False

from TNAnalysis.loader import lib
from TNAnalysis.internal import enum_to_object, function_to_map, function_to_double_map

from json import dumps

enums = {}

enum_to_object(enums, lib.Fill, 'Mode')
enum_to_object(enums, lib.ORSelection, 'Mode')
enum_to_object(enums, lib.ChargeFlip, 'Mode')
enum_to_object(enums, lib.FakeEstimation, 'Mode')
enum_to_object(enums, lib.StatEnhancementTT, 'Mode')
enum_to_object(enums, lib.HadronicWEstimation, 'Mode')
enum_to_object(enums, lib.HadronicTopEstimation, 'Mode')
enum_to_object(enums, lib.HiggsEstimation, 'Mode')
enum_to_object(enums, lib.TTbarReweighting, 'Mode')

enum_to_object(enums, lib.LeptonChannel, 'Type')
enum_to_object(enums, lib.LeptonSign, 'Type')
enum_to_object(enums, lib.Quantity, 'Type')
enum_to_object(enums, lib.Trigger, 'Type')
enum_to_object(enums, lib.Truth, 'Mode')

enum_to_object(enums, lib.ElectronID, 'Type')
enum_to_object(enums, lib.ElectronIsolation, 'Type')
enum_to_object(enums, lib.MuonReco, 'Type')
enum_to_object(enums, lib.MuonIsolation, 'Type')
enum_to_object(enums, lib.TauID, 'Type')
enum_to_object(enums, lib.PhotonIsolation, 'Type')
enum_to_object(enums, lib.FlavourTagging, 'Type')

enum_to_object(enums, lib.Publication, 'Type')
enum_to_object(enums, lib.PlotSize, 'Type')
enum_to_object(enums, lib.Ratio, 'Type')
enum_to_object(enums, lib.Legend, 'Type')

enum_to_object(enums, lib.Color, 'Type')
enum_to_object(enums, lib.BaseColor, 'Type')
enum_to_object(enums, lib.FillColor, 'Type')
enum_to_object(enums, lib.FillLineColor, 'Type')
enum_to_object(enums, lib.FillStyle, 'Type')
enum_to_object(enums, lib.Palette, 'Type')

enum_to_object(enums, lib.Systematics, 'Type', suffix=True)

enum_to_object(enums, lib.Unfolding, 'Type', suffix=True)
enum_to_object(enums, lib.Unfolding, 'SysMode', suffix=True)
enum_to_object(enums, lib.Unfolding, 'TheoryMode', suffix=True)
enum_to_object(enums, lib.Unfolding, 'AcceptanceMode', suffix=True)
enum_to_object(enums, lib.Unfolding, 'BreakdownMode', suffix=True)
enum_to_object(enums, lib.Unfolding, 'PlotMode', suffix=True)

function_to_map(enums, 'channel_id', 'LeptonChannel',
                lib.channel_id)
function_to_map(enums, 'channel_latex', 'LeptonChannel',
                lib.channel_latex)
function_to_double_map(enums, 'channel_sign', 'LeptonChannel', 'LeptonSign',
                       lib.channel_sign)
function_to_map(enums, 'quantity_name', 'Quantity',
                lib.quantity_name)
function_to_map(enums, 'quantity_label', 'Quantity',
                lib.quantity_label)
function_to_map(enums, 'sign_label', 'LeptonSign',
                lib.sign_label)

print(dumps(enums))
