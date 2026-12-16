package core

import (
	"sync"
)

const (
	PKG_KERNEL = iota
	PKG_CONTROL
	PKG_LIBRARY
	PKG_SOFTWARE
)

type StartupConfig struct {
	RootPath   string
	AppName    string
	AppArgs    []string
	Kernel     string
	Control    string
	Library    string
	Software   string
	RemoveFlag bool
	Duration   int
	BeforeRun  []string
}

type EnvConfig struct {
	Envs     map[string]string
	EnvFiles []string
}

type VersionInfo struct {
	Type      int
	Latest    string
	Secondary string
	Temp      string
	Olds      []string
}

var versionMap map[string]VersionInfo
var versionMapMutex sync.Mutex
