// SPDX-License-Identifier: GPL-2.0-only
/*
 * Driver for the PCM5102A codec
 * Modified for recalbox i2s dac
 *
 * Author:	Florian Meier <florian.meier@koalo.de>
 *		Copyright 2013
 * Author:	digitalLumberjack <digitalLumberjack@gmail.com>
 *		Copyright 2023
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/platform_device.h>

#include <linux/gpio.h>
#include <linux/gpio/consumer.h>

#include <sound/soc.h>

struct max98357a_priv {
  struct gpio_desc *sdmode;
  unsigned int sdmode_delay;
  int sdmode_switch;
};

static int max98357a_daiops_trigger(struct snd_pcm_substream *substream,
                                    int cmd, struct snd_soc_dai *dai)
{
  struct snd_soc_component *component = dai->component;
  struct max98357a_priv *max98357a =
    snd_soc_component_get_drvdata(component);

  if (!max98357a->sdmode)
    return 0;

  printk(KERN_INFO "trigger: %d\n", cmd);

  switch (cmd) {
    case SNDRV_PCM_TRIGGER_START:
    case SNDRV_PCM_TRIGGER_RESUME:
    case SNDRV_PCM_TRIGGER_PAUSE_RELEASE:

      if (max98357a->sdmode_switch)
      {
        mdelay(max98357a->sdmode_delay);
        gpiod_set_value(max98357a->sdmode, 1);
        printk(KERN_INFO
        "digicade: enable sound\n");
      }
      break;
    case SNDRV_PCM_TRIGGER_STOP:
    case SNDRV_PCM_TRIGGER_SUSPEND:
    case SNDRV_PCM_TRIGGER_PAUSE_PUSH:
      gpiod_set_value(max98357a->sdmode, 0);
      printk(KERN_INFO "digicade: disable sound\n");
      break;
  }

  return 0;
}
static int max98357a_sdmode_event(struct snd_soc_dapm_widget *w,
                                  struct snd_kcontrol *kcontrol, int event)
{
  struct snd_soc_component *component =
    snd_soc_dapm_to_component(w->dapm);
  struct max98357a_priv *max98357a =
    snd_soc_component_get_drvdata(component);

  printk(KERN_INFO
  "digicade: event : %d %04x\n", event, event);
  if (event & SND_SOC_DAPM_POST_PMU)
    max98357a->sdmode_switch = 1;
  else if (event & SND_SOC_DAPM_PRE_PMD)
    max98357a->sdmode_switch = 0;

  return 0;
}

static const struct snd_soc_dapm_widget max98357a_dapm_widgets[] = {
  SND_SOC_DAPM_OUTPUT("Speaker"),
  SND_SOC_DAPM_OUT_DRV_E("SD_MODE", SND_SOC_NOPM, 0, 0, NULL, 0,
                         max98357a_sdmode_event,
                         SND_SOC_DAPM_PRE_PMU	| SND_SOC_DAPM_POST_PMU | SND_SOC_DAPM_PRE_PMD | SND_SOC_DAPM_POST_PMD | SND_SOC_DAPM_PRE_REG | SND_SOC_DAPM_POST_REG | SND_SOC_DAPM_WILL_PMU | SND_SOC_DAPM_WILL_PMD),
};

static const struct snd_soc_dapm_route max98357a_dapm_routes[] = {
  {"SD_MODE", NULL, "HiFi Playback"},
  {"Speaker", NULL, "SD_MODE"},
};

static const struct snd_soc_dai_ops max98357a_dai_ops = {
  .trigger        = max98357a_daiops_trigger,
};

static struct snd_soc_dai_driver recalbox_i2s_dai = {
  .name = "pcm5102a-hifi",
  .playback = {
    .stream_name	= "HiFi Playback",
    .channels_min = 8,
    .channels_max = 8,
    .rates = SNDRV_PCM_RATE_8000_384000,
    .formats = SNDRV_PCM_FMTBIT_S16_LE |
               SNDRV_PCM_FMTBIT_S24_LE |
               SNDRV_PCM_FMTBIT_S32_LE
  },
  .ops    = &max98357a_dai_ops,
};

static int tas2562_suspend(struct snd_soc_component *component)
{
  struct max98357a_priv *max98357a =
    snd_soc_component_get_drvdata(component);

  if (!max98357a->sdmode)
    return 0;

  printk(KERN_INFO
  "digicade: shutdown from suspend\n");
  gpiod_set_value(max98357a->sdmode, 0);

  return 0;
}

static int tas2562_resume(struct snd_soc_component *component)
{
  struct max98357a_priv *max98357a =
    snd_soc_component_get_drvdata(component);

  if (!max98357a->sdmode)
    return 0;

  printk(KERN_INFO
  "digicade: start from resume\n");
  gpiod_set_value(max98357a->sdmode, 1);

  return 0;
}

static struct snd_soc_component_driver soc_component_dev_recalbox_i2s = {
  .idle_bias_on		= 1,
  .use_pmdown_time	= 1,
  .endianness		= 1,
  .dapm_widgets		= max98357a_dapm_widgets,
  .num_dapm_widgets	= ARRAY_SIZE(max98357a_dapm_widgets),
  .dapm_routes		= max98357a_dapm_routes,
  .num_dapm_routes	= ARRAY_SIZE(max98357a_dapm_routes),

  .suspend		= tas2562_suspend,
  .resume			= tas2562_resume,
};

static int recalbox_i2s_probe(struct platform_device *pdev)
{
    struct max98357a_priv *max98357a;
    int ret;

    max98357a = devm_kzalloc(&pdev->dev, sizeof(*max98357a), GFP_KERNEL);
    if (!max98357a)
      return -ENOMEM;

    max98357a->sdmode = devm_gpiod_get_optional(&pdev->dev,
                                                "sdmode", GPIOD_OUT_LOW);
    if (IS_ERR(max98357a->sdmode))
      return PTR_ERR(max98357a->sdmode);

    ret = device_property_read_u32(&pdev->dev, "sdmode-delay",
                                   &max98357a->sdmode_delay);
    if (ret) {
      max98357a->sdmode_delay = 0;
      dev_dbg(&pdev->dev,
              "no optional property 'sdmode-delay' found, "
              "default: no delay\n");
    }

    dev_set_drvdata(&pdev->dev, max98357a);

  return devm_snd_soc_register_component(&pdev->dev, &soc_component_dev_recalbox_i2s,
                                         &recalbox_i2s_dai, 1);
}

static const struct of_device_id recalbox_i2s_of_match[] = {
  { .compatible = "recalbox_i2s", },
  { }
};
MODULE_DEVICE_TABLE(of, recalbox_i2s_of_match);

static struct platform_driver recalbox_i2s_driver = {
  .probe		= recalbox_i2s_probe,
  .driver		= {
    .name	= "recalbox_i2s",
    .of_match_table = recalbox_i2s_of_match,
  },
};

module_platform_driver(recalbox_i2s_driver);

MODULE_DESCRIPTION("Recalbox I2S Audio");
MODULE_AUTHOR("Florian Meier <florian.meier@koalo.de>, digitalLumberjack <digitalLumberjack@gmail.com>");
MODULE_LICENSE("GPL v2");
