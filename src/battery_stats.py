# encoding: utf-8

# 배터리 통계(기울기, 편차)를 구하기 위한 스크립트
# 커널 드라이버를 이용해 raw_data 를 추출한 다음 실행할것

#  sudo apt install python-scipy

from scipy import stats

# ze6350 배터리 방전 샘플 30분 주기
raw_data = '''
18-09-11 14:01:32: 957
18-09-11 14:30:34: 952
18-09-11 15:00:36: 946
18-09-11 15:30:37: 940
18-09-11 16:01:39: 936
18-09-11 16:30:41: 929
18-09-11 17:00:42: 924
18-09-11 17:30:45: 919
18-09-11 18:00:46: 916
18-09-11 18:30:48: 912
18-09-11 19:00:50: 908
18-09-11 19:30:52: 904
18-09-11 20:00:53: 900
18-09-11 20:30:55: 895
18-09-11 21:00:57: 892
18-09-11 21:30:58: 889
18-09-11 22:00:00: 886
18-09-11 22:30:01: 884
18-09-11 23:00:03: 883
18-09-11 23:30:04: 883
18-09-12 00:00:06: 881
18-09-12 00:30:07: 880
18-09-12 01:00:09: 879
18-09-12 01:30:11: 875
18-09-12 02:00:12: 873
18-09-12 02:30:14: 871
18-09-12 03:00:16: 868
18-09-12 03:30:17: 864
18-09-12 04:00:19: 861
18-09-12 04:30:21: 859
18-09-12 05:00:23: 831
'''

samples = []

for l in raw_data.split('\n'):
    val = l.split(': ')
    if len(val) > 1:
        samples.append(int(val[1]))
        
samples_size = len(samples)
samples = sorted(samples)
percents = []
unit = 100.0 / samples_size

i = 0;
for s in range(samples_size):
    percents.append(s * unit)
    i += 1

slope, intercept, r_value, p_value, stderr = stats.linregress(samples, percents)

intercept += 10 # 만충레벨의 오차를 감안해서 100%가 충분히 나오도록 함과 동시에 완전방전 
                # 이전에 0%표기 및 충전 경고를 할 수 있도록 편차 보정
                
print ('static const float slope={0};\n'
       'static const float intercept={1};'.format(slope, intercept))
