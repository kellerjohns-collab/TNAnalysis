from TNAnalysis.config import JobConfigBase, Range, Variation
from TNAnalysis.enums import (
    ChargeFlip,
    Fill,
    LeptonChannel,
    LeptonSign,
    Quantity,
    Trigger,
)
from ttHcc.common import SamplesPreselection


class JobConfig(JobConfigBase):
    disableFakes = True
    fillMode = Fill.DiLeptonPreselection
    triggerType = Trigger.SingleLepton
    chargeFlipMode = ChargeFlip.Egamma
    channels = [
        LeptonChannel.DiLepton,
    ]
    variations = [
        Variation(
            "preselection",
            LeptonSign.AnySign,
            ranges=[
                Range(Quantity.Ptl1, 30, "inf"),
                Range(Quantity.Ptl2, 30, "inf"),
            ],
        ),
    ]
    samples = SamplesPreselection
