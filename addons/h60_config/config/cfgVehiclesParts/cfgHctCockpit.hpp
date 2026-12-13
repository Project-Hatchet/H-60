// A pilot seat: its Hatchet project and modules. The interaction points are in h60_hatchet.
projectPrefix = "hct_h60";
class modules {
  class ground {
    startOnEnter = 1;
  };
  class fd: ground {};
  class jvmf: ground {};
  class flir: ground {};
  class misc: ground {};
  class cas: ground {};
  class ui: ground {
    startOnEnter = 0;
  };
};
