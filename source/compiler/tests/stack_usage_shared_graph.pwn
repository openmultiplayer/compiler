main()
{
  left0();
  right0();
}

left0() { left1(); right1(); }
right0() { left1(); right1(); }
left1() { left2(); right2(); }
right1() { left2(); right2(); }
left2() { left3(); right3(); }
right2() { left3(); right3(); }
left3() { left4(); right4(); }
right3() { left4(); right4(); }
left4() { left5(); right5(); }
right4() { left5(); right5(); }
left5() { left6(); right6(); }
right5() { left6(); right6(); }
left6() { left7(); right7(); }
right6() { left7(); right7(); }
left7() { left8(); right8(); }
right7() { left8(); right8(); }
left8() { left9(); right9(); }
right8() { left9(); right9(); }
left9() { left10(); right10(); }
right9() { left10(); right10(); }
left10() { left11(); right11(); }
right10() { left11(); right11(); }
left11() { left12(); right12(); }
right11() { left12(); right12(); }
left12() { left13(); right13(); }
right12() { left13(); right13(); }
left13() { left14(); right14(); }
right13() { left14(); right14(); }
left14() { left15(); right15(); }
right14() { left15(); right15(); }
left15() { left16(); right16(); }
right15() { left16(); right16(); }
left16() { left17(); right17(); }
right16() { left17(); right17(); }
left17() { left18(); right18(); }
right17() { left18(); right18(); }
left18() { left19(); right19(); }
right18() { left19(); right19(); }
left19() { leaf(); }
right19() { leaf(); }

leaf()
{
  new values[100];
  return values[0];
}
