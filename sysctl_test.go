package rkaiq;

import "testing"

func TestGetSensor(t *testing.T) {
	r := &RKAIQ{}
	r.GetSensor("m00_b_ov13850 1-0010")
}