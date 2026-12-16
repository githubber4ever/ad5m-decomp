package core

import (
	"fmt"
	"logger"
	"os"

	"github.com/Unknwon/goconfig"
)

func setEnvs(envCfg EnvConfig, latest bool) bool {
	for _, f := range envCfg.EnvFiles {
		if f == "" {
			continue
		}
		p, ok := replaceVersionString(f, latest)
		if !ok {
			logger.Error("replace version string (%s) fail", f)
			return false
		}
		loadSubEnv(envCfg.Envs, p)
	}
	for k, v := range envCfg.Envs {
		if k == "" || v == "" {
			continue
		}
		if !setEnv(k, v, latest) {
			logger.Error("set env (%s) val (%s) error", k, v)
			return false
		}
	}
	logger.Debug("Envs: %s", fmt.Sprint(os.Environ()))
	return true
}

func loadSubEnv(envs map[string]string, cfgFile string) error {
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

	p := FullDir(cfgFile)
	if vals, err := cfg.GetSection(""); err == nil {
		for k := range vals {
			if val, err := cfg.GetValue("", k); err == nil {
				val = MakeFullPaths(val, p, ":")
				envs[k] = os.ExpandEnv(val)
			}
		}
	}
	return nil
}

func setEnv(env, val string, latest bool) bool {
	str, ok := replaceVersionString(val, latest)
	if !ok {
		logger.Error("replace version string (%s) fail", val)
		return false
	}
	if err := os.Setenv(env, str); err != nil {
		logger.Error("set env (%s) (%s) error, %s", env, str, err.Error())
		return false
	}
	logger.Info("set %s: %s success", env, str)
	return true
}
