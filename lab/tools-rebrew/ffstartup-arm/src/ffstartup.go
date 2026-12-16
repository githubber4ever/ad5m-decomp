package main

import (
	"core"
	"flag"
	"fmt"
	"logger"
	"os"
	"path/filepath"
	"runtime/debug"
	"strconv"
	"strings"

	"github.com/Unknwon/goconfig"
)

const version = "1.0.0"

type CommonConfig struct {
	LogDir     string
	LogLevel   int
	LogConsole bool
}

var (
	helpFlag   bool
	verFlag    bool
	cfgName    string
	appArgs    string
	commCfg    CommonConfig
	startupCfg core.StartupConfig
	envCfg     core.EnvConfig
)

func init() {
	flag.BoolVar(&helpFlag, "h", false, "display thi help message and exit")
	flag.BoolVar(&verFlag, "v", false, "output version information and exit")
	flag.StringVar(&cfgName, "f", "", "config file")
	flag.StringVar(&startupCfg.RootPath, "P", "", "root path")
	flag.StringVar(&startupCfg.AppName, "e", "", "execute application name")
	flag.StringVar(&appArgs, "a", "", "execute application args, separated by semicolon(;)")

	commCfg.LogDir = "."
	commCfg.LogLevel = 1
	commCfg.LogConsole = false

	startupCfg.Kernel = "kernel"
	startupCfg.Control = "control"
	startupCfg.Library = "library"
	startupCfg.Software = "software"
	startupCfg.RemoveFlag = true
	startupCfg.Duration = 30
}

func parseConfigs() error {
	flag.Parse()
	if helpFlag {
		fmt.Printf("Usage of %s:\n", os.Args[0])
		flag.PrintDefaults()
		os.Exit(0)
	}
	if verFlag {
		fmt.Printf("Version of %s: %s\n", os.Args[0], version)
		os.Exit(0)
	}
	if appArgs != "" {
		startupCfg.AppArgs = strings.Split(appArgs, ";")
	}
	if cfgName != "" {
		if err := parseConfig(cfgName); err != nil {
			fmt.Println("parse config error, ", err)
			return err
		}
	}
	return nil
}

func parseConfig(cfgFile string) error {
	st, err := os.Stat(cfgFile)
	if err != nil {
		fmt.Println("config file not exit: ", cfgFile)
		return err
	}
	if !st.Mode().IsRegular() {
		fmt.Println("config file not regular: ", cfgFile)
		return err
	}
	cfg, err := goconfig.LoadConfigFile(cfgFile)
	if err != nil {
		fmt.Println("goconfig LoadConfigFile error: ", cfgFile)
		return err
	}

	p := core.FullDir(cfgFile)

	if val, err := cfg.GetValue("common", "LogDir"); err == nil {
		commCfg.LogDir = core.MakeFullPath(val, p)
	}
	if val, err := cfg.Int("common", "LogLevel"); err == nil {
		commCfg.LogLevel = val
	}
	if val, err := cfg.Bool("common", "LogConsole"); err == nil {
		commCfg.LogConsole = val
	}

	if startupCfg.RootPath == "" {
		if val, err := cfg.GetValue("startup", "RootPath"); err == nil {
			startupCfg.RootPath = core.MakeFullPath(val, p)
		}
	}
	if startupCfg.AppName == "" {
		if val, err := cfg.GetValue("startup", "AppName"); err == nil {
			startupCfg.AppName = val
		}
	}
	if len(startupCfg.AppArgs) == 0 {
		if val, err := cfg.GetValue("startup", "AppArgs"); err == nil {
			startupCfg.AppArgs = core.SplitAndMakeFullPath(val, p, ";")
		}
	}
	if val, err := cfg.GetValue("startup", "Kernel"); err == nil {
		startupCfg.Kernel = val
	}
	if val, err := cfg.GetValue("startup", "Control"); err == nil {
		startupCfg.Control = val
	}
	if val, err := cfg.GetValue("startup", "Library"); err == nil {
		startupCfg.Library = val
	}
	if val, err := cfg.GetValue("startup", "Software"); err == nil {
		startupCfg.Software = val
	}
	if val, err := cfg.GetValue("startup", "BeforeRun"); err == nil {
		startupCfg.BeforeRun = core.SplitAndMakeFullPath(val, p, ";")
	}
	if val, err := cfg.GetValue("startup", "Duration"); err == nil {
		if d, err := strconv.Atoi(val); err == nil {
			startupCfg.Duration = d
		} else {
			fmt.Printf("Duration not valid (%s), %s\n", val, err.Error())
		}
	}
	if val, err := cfg.Bool("startup", "RemoveFlag"); err == nil {
		startupCfg.RemoveFlag = val
	}

	if vals, err := cfg.GetSection("env"); err == nil {
		envCfg.Envs = make(map[string]string)
		for k := range vals {
			if val, err := cfg.GetValue("env", k); err == nil {
				if k == "EnvFile" {
					envCfg.EnvFiles = core.SplitAndMakeFullPath(val, p, ";")
				} else {
					val = core.MakeFullPaths(val, p, ":")
					envCfg.Envs[k] = os.ExpandEnv(val)
				}
			}
		}
	}

	logger.Info("d: %s", fmt.Sprint(commCfg))
	logger.Info("envcfg: %s", fmt.Sprint(envCfg))
	return nil
}

func setLog(dir string, level int, console bool) error {
	return logger.Config(filepath.Join(dir, filepath.Base(os.Args[0])+".log"), level, console)
}

func main() {
	logger.Info("%s start", os.Args[0])
	if err := parseConfigs(); err != nil {
		return
	}
	if err := setLog(commCfg.LogDir, commCfg.LogLevel, commCfg.LogConsole); err != nil {
		fmt.Println("config logger error, ", err.Error())
	}
	logger.Info("%s version: %s", os.Args[0], version)
	defer func() {
		if err, ok := recover().(error); ok {
			logger.Error("panic in %v", err)
			logger.Error(string(debug.Stack()))
		}
	}()

	if !core.Startup(startupCfg, envCfg) {
		logger.Error("core.startup error")
	}
	logger.Info("%s end", os.Args[0])
}
